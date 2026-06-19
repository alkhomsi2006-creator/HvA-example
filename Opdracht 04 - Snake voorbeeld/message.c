/*
 * message.c
 */

#include <string.h>

#include "message.h"


#ifdef DEBUG_PC
#define DEBUG 1
#else
#define DEBUG 0
#endif


static inline uint16_t get_idx(uint16_t, uint16_t);


MessageBuffer* create_message_buffer(size_t message_len)
{
  if ( message_len > 0 ) {
    MessageBuffer* mb = (MessageBuffer*) malloc(sizeof(MessageBuffer));
    if ( mb != NULL ) {
      mb->buffer = (uint8_t*) calloc(BUFFER_SIZE, sizeof(uint8_t));
      mb->buffer_pending = (uint8_t*) calloc(BUFFER_SIZE, sizeof(uint8_t));
      mb->buffer_start = 0;
      mb->buffer_length = 0;
      mb->message_flag = false;
      mb->busy_flag = false;
      mb->message = create_message(message_len);
      mb->state = state_pre0;
    }
    return mb;
  } else {
    return NULL;
  }
}

Message* create_message(size_t message_len)
{
  Message* msg = (Message*) malloc(sizeof(Message));
  if ( msg != NULL ) {
    msg->string = (uint8_t*) calloc(message_len, sizeof(uint8_t));
    msg->message_length = message_len;
    msg->seq_nr = 0;
    msg->message_received = false;
  }
  return msg;
}

void delete_message(Message* msg)
{
  if ( msg->string != NULL )
    free(msg->string);
  free(msg);
}

void delete_message_buffer(MessageBuffer* mb)
{
  if ( mb != NULL ) {
    if ( mb->buffer != NULL )
      free(mb->buffer);
    if ( mb->buffer_pending != NULL )
      free(mb->buffer_pending);
    if ( mb->message != NULL )
      delete_message(mb->message);
    free(mb);
  }
}

void process_message(MessageBuffer* mb)
{
  // enter critical section
  mb->busy_flag = true;

  while ( mb->state != state_check && mb->state != state_done )
    (*mb->state)(mb);

  if ( mb->state == state_check ) {
    int buf_start = mb->buffer_start;
    int msg_len = mb->message->message_length;

    uint8_t crc;
    if ( msg_len == MESSAGE_LEN_PC ) {
      crc = (uint8_t) mb->buffer[get_idx(buf_start, MSG_CRC_PC_IDX)];
    } else {
      crc = (uint8_t) mb->buffer[get_idx(buf_start, MSG_CRC_ES_IDX)];
    }

    if ( crc == get_crc(mb->buffer, buf_start, msg_len-1) ) {
      // Found a message, copy the bytes from the buffer to the message.
      // A simple memcpy won't do here, since we're using a circular buffer.
      // We could split it into 2 memcpy's, but a for-loop will do nicely
      // for now.
      int idx;
      for ( int i=0; i<msg_len; i++ ) {
        idx = (mb->buffer_start + i) & BUFFER_MASK;
        mb->message->string[i] = mb->buffer[idx];
      }

      //now clear the bytes from the buffer
      mb->buffer_start = (mb->buffer_start + msg_len) & BUFFER_MASK;
      mb->buffer_length -= msg_len;

      // if not enough bytes in the buffer, clear the message flag
      if ( mb->buffer_length < msg_len )
        mb->message_flag = false;

      mb->message->message_received = true;
    } else {
      mb->message->message_received = false;
      // crc has failed: we know we can at least removed the first two
      // bytes in the buffer (the preamble)
      // (a more agressive and performant approach is to remove msg_len
      // amount of bytes)
      mb->buffer_start = (mb->buffer_start + msg_len) & BUFFER_MASK;
      if (mb->buffer_length < msg_len) {
        if (DEBUG) {
          printf("while removing msg: buf_len was smaller than msg_len!\n");
        }
        mb->buffer_length = 0;
      } else {
        mb->buffer_length -= msg_len;
      }

      if (mb->buffer_length < msg_len) {
        mb->message_flag = false;
      }
      if (DEBUG) {
        printf("Message CRC was rejected!\n");
      }
    }
  } else {
    // mb->state == state_done
    mb->message->message_received = false;
    // Reset state to initial state for the next bytes
    mb->state = state_pre0;
  }

  // reset the state back to the initial state
  mb->state = state_pre0;

  // leave critical section
  mb->busy_flag = false;
}

bool message_available(MessageBuffer *mb)
{
  if (mb->message_flag && !mb->message->message_received) {
    if (DEBUG) {
      printf("message available?\n");
    }

    process_message(mb);

    return mb->message->message_received;
  } else {
    if (DEBUG) {
      printf("message NOT available!\n");
    }
    return false;
  }
}

void set_message_read(MessageBuffer *mb) {
  // Reset the message_received flag, such that a new message can
  // be copied into the message struct.
  mb->message->message_received = false;
}

uint8_t get_crc(uint8_t *buffer, int start, int len)
{
  int i, j;
  uint8_t crc = 0;

  for (i=start; i<(start+len); i++) {
    crc ^= buffer[i];
    for (j=0; j<8; j++) {
      if (crc & 1)
        crc ^= MSG_CRC7_POLY;
      crc >>= 1;
    }
  }

  return crc;
}


void prepare_message(Message* message)
{
  uint8_t crc;

  // place the preamble in the first two bytes of the message
  message->string[MSG_PREAMBLE_IDX] = MSG_PREAMBLE0;
  message->string[MSG_PREAMBLE_IDX+1] = MSG_PREAMBLE1;

  // put the sequence number in the second two bytes of the message
  set_word(message, MSG_SEQUENCE_NR_IDX, message->seq_nr);

  // Compute the crc and put it at the end of the message
  crc = get_crc(message->string, 0, message->message_length-1);

  if ( message->message_length == MESSAGE_LEN_PC ) {
    message->string[MSG_CRC_PC_IDX] = crc;
  } else {
    message->string[MSG_CRC_ES_IDX] = crc;
  }
}

void state_pre0(MessageBuffer* mb)
{
  // In this state, we're waiting for the first byte of the
  // preamble to appear.
  uint8_t byte = mb->buffer[mb->buffer_start];

  if ( byte == MSG_PREAMBLE0 ) {
    // switch to next state
    mb->state = state_pre1;
  } else {
    // not the byte we expected, drop byte
    mb->buffer_start = (mb->buffer_start+1) & BUFFER_MASK;
    mb->buffer_length -= 1;

    // if the number of received bytes in the buffer is smaller
    // than the message length, stop
    if ( mb->buffer_length < mb->message->message_length ) {
      mb->state = state_done;
      mb->message_flag = false;
    }
  }
}

void state_pre1(MessageBuffer* mb)
{
  // In this state, we're waiting for the second byte of the
  // preamble to appear.
  uint8_t byte = mb->buffer[get_idx(mb->buffer_start,1)];

  if ( byte == MSG_PREAMBLE1 ) {
    // switch to next state
    mb->state = state_check;
  } else {
    // not the byte we expected

    // could it be the first byte of the preamble?
    if ( byte == MSG_PREAMBLE0 ) {
      // stay in the current state but the start of the
      // buffer is shifted
      mb->buffer_start = get_idx(mb->buffer_start,1);
      mb->buffer_length -= 1;

      // we're still in business unless there's not enough bytes
      if ( mb->buffer_length < mb->message->message_length ) {
        mb->state = state_done;
        mb->message_flag = false;
      }
    }
    else {
      // no, drop two bytes
      mb->buffer_start = (mb->buffer_start+2) & BUFFER_MASK;
      mb->buffer_length -= 2;
      // if the number of received bytes in the buffer is smaller
      // than the message length, stop
      if ( mb->buffer_length < mb->message->message_length ) {
        mb->state = state_done;
        mb->message_flag = false;
      } else {
        mb->state = state_pre0; // start over
      }
    }
  }
}

void state_check(MessageBuffer* mb)
{
  // reached a state where the preamble was found and enough
  // bytes are in the buffer to check the preamble!
}

void state_done(MessageBuffer* mb)
{
  // reached a state where the preamble was not found
  // and not enough bytes are left to keep searching
}

void store_byte(MessageBuffer* mb, uint8_t byte)
{
  // this method is called by the uart.c upon receiving one byte

  // the static var will keep state in between method calls
  static unsigned int pending = 0;

  if ( !mb->busy_flag ) {
    // first check to see if there were pending bytes
    if ( pending > 0 ) {
      for ( int i=0; i<pending; i++ ) {
        if ( mb->buffer_length < BUFFER_SIZE ) {
          mb->buffer[get_idx(mb->buffer_start,mb->buffer_length)] =
            mb->buffer_pending[i];
          mb->buffer_length += 1;
        }
      }
      pending=0;
    }
    // add current byte
    if ( mb->buffer_length < BUFFER_SIZE-1 ) {
      mb->buffer[get_idx(mb->buffer_start,mb->buffer_length)] = byte;
      mb->buffer_length += 1;
    }
  } else {
    // process is doing something, put the byte in a temp buffer
    if ( pending < BUFFER_SIZE-1 ) {
      mb->buffer_pending[pending++] = byte;
    }
  }

  // implementation decision:
  //    if buffer is full, new bytes are dropped
  //    (as opposed to start of the buffer is dropped)

  // if enough bytes in the buffer for a prospective message set flag
  if ( !mb->message_flag && mb->buffer_length >= mb->message->message_length ) {
    if (DEBUG) {
      printf("Enough bytes setting message_flag, buf_len=%d msg_len=%d\n",
             mb->buffer_length, mb->message->message_length);
    }
    mb->message_flag = true;
  } else {
    if (DEBUG) {
      printf("Not enough bytes or flag was true, buf_len=%d msg_len=%d\n",
             mb->buffer_length, mb->message->message_length);
      printf("Message flag was %s\n", mb->message_flag ? "true" : "false");
    }
  }
}

void set_byte(Message* message, int idx, uint8_t byte)
{
  if ( message != NULL ) {
    message->string[idx] = byte;
  }
}

uint8_t get_byte(Message* message, int idx)
{
  if ( message != NULL ) {
    return message->string[idx];
  } else {
    return 0xFF;
  }
}

void set_word(Message* message, int idx, uint16_t word)
{
  if ( message != NULL ) {
    message->string[idx+1] = (uint8_t) (word >> 8);
    message->string[idx] = (uint8_t) (word & 0xFF);
  }
}

uint16_t get_word(Message* msg, int idx)
{
  if ( msg != NULL ) {
    uint16_t hibyte = ((uint16_t) msg->string[idx+1]) << 8;
    uint16_t lobyte = (uint16_t) msg->string[idx];

    return hibyte + lobyte;
  }
  return 0xFFFF;
}


static inline uint16_t get_idx(uint16_t start, uint16_t idx)
{
  return (start + idx) & BUFFER_MASK;
}
