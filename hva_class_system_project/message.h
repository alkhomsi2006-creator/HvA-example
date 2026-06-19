/*!
 * \brief This is the message library library, which implements
 *        a simple protocol for exchanging messages over a serial
 *        communication line.
 *
 * \author Caspar Treijtel
 *
 *
 * message.h
 *
 * Message format
 *
 * Manager (PC) sends 7 bytes in each message.
 *
 *  | preamble |   seq nr  | sensor | command | crc |
 *  -------------------------------------------------
 *  |  P0 | P1 | NR0 | NR1 |   S0   |   C0    | CRC |
 *
 * Subordinate (ES) sends 12 bytes in each message.
 *
 *  | preamble |   seq nr  | sensor | val | val | val | val | val | val | crc |
 *  ---------------------------------------------------------------------------
 *  |  P0 | P1 | NR0 | NR1 |   S0   | V00 | V01 | V10 | V11 | V20 | V21 | CRC |
 *
 *
 * Further details on the the contents of the data bytes are found in the
 * sensor_messages library.
 *
 */

#ifndef MESSAGE_H
#define MESSAGE_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * The following defines are the start indexes in the message array of the
 * various message contents. They are listed for PC and for ES.
 */
#define MSG_PREAMBLE_IDX      0    // PC + ES
#define MSG_SEQUENCE_NR_IDX   2    // PC + ES
#define MSG_SENSOR_IDX        4    // PC + ES
#define MSG_COMMAND_IDX       5    // PC
#define MSG_SENSOR_VALUE_IDX  5    // ES
#define MSG_CRC_PC_IDX        6    // ES
#define MSG_CRC_ES_IDX        11   // ES

#define MESSAGE_LEN_PC        7    // PC
#define MESSAGE_LEN_ES        12   // ES


// BUFFER_SIZE must be a power of 2 for efficient
// calculation of the remainder, needed for the
// circular buffer.
// The BUFFER_MASK is set for a specific BUFFER_SIZE: change *none* or *BOTH*!!
#define BUFFER_SIZE 4096   // 2^12
#define BUFFER_MASK 0xFFF  // 0b0000_1111_1111_1111 (logical AND -> remainder)
// ~BUFFER_SIZE


// Each message starts with a preamble, which is used for easy recognition
// of the start of a message.
#define MSG_PREAMBLE0 0x44 // in ascii table this is 'U'
#define MSG_PREAMBLE1 0x55 // in ascii table this is 'D'


#define MSG_CRC7_POLY 0x91;


/**
 * Data structure for one message.
 */
typedef struct message_struct {
  uint8_t *string;
  uint8_t message_length;
  uint16_t seq_nr;
  uint8_t crc;
  bool message_received;
} Message;

/**
 * Data structure for the reception of messages.
 * Upon reception of a byte trough the UART, the
 * byte will be put into the buffer (ring buffer).
 *
 * The struct also has a pointer 'state' to a function
 * representing the current state and that will set the
 * the next state in the MessageBuffer.
 *
 * A special pending buffer is used for preventing race conditions,
 * if the flag busy_flag is set, received bytes will be temporarily
 * added to the pending buffer. Always protect a critical section.
 */
typedef struct message_buffer_struct MessageBuffer;
struct message_buffer_struct {
  uint8_t *buffer;
  uint8_t *buffer_pending;
  uint8_t *buf_tmp;
  uint16_t buffer_start;
  uint16_t buffer_length;
  Message *message;
  bool message_flag;
  bool busy_flag;
  void (*state)(MessageBuffer *mb);
};

/**
 * These are state machine functions that are used for recognizing a new
 * message. Upon receiving a byte, it starts in state_pre0, if the first
 * byte of the preamble is read it switches to the next state for recognizing
 * the 2nd byte of the preamble (etc. etc.).
 *
 * The state machine protects the application from data loss (such as bit
 * flips or lost bytes). The message handling library will recover from
 * data loss by always recognizing the next 'good' message.
 */
void state_pre0(MessageBuffer *mb);
void state_pre1(MessageBuffer *mb);
void state_check(MessageBuffer *mb);
void state_done(MessageBuffer *mb);

/**
 * Create the data structure for sending or receiving messages.
 * The message_len depends on whether you want to send or receive
 * messages. The length should always be the complete length, including
 * the header and CRC byte.
 */
MessageBuffer *create_message_buffer(size_t message_len);

/**
 * Delete the data structure, free all memory that is used by it.
 */
void delete_message_buffer(MessageBuffer *mb);

/**
 * Create a new empty message struct.
 */
Message *create_message(size_t message_len);

/**
 * Delete a message struct, free all memory that is used by it.
 */
void delete_message(Message* msg);

/**
 * Process a string of bytes that has been received through
 * the serial line (UART). The received bytes will be read
 * from the Buffer struct and put in the Message struct.
 * After putting the buffered message in the Message struct,
 * the buffer's bytes will be cleared.
 *
 * If, e.g. due to lost bytes, no message could be
 * processed, the non-matching bytes will be cleared from
 * the buffer, up until an empty buffer or a possible
 * incomplete message candidate (looking at the preamble at
 * the start of the message).
 */
void process_message(MessageBuffer *mb);

bool message_available(MessageBuffer *mb);

void set_message_read(MessageBuffer *mb);

uint8_t get_crc(uint8_t *buffer, int start, int len);

/**
 * Prepare a message for sending.
 *  - place the preamble in the first two bytes of the message
 *  - put the sequence number in the second two bytes of the message
 *  - calculate the crc8 and put at the end of the message
 *
 * Pre condition: all data bytes have already be set
 * Post condition: message is ready for transport
 */
void prepare_message(Message *m);

/**
 * Receive an incoming byte and store in the buffer for future
 * processing. If enough bytes have been stored, a flag is set
 * to indicate a possible message can be processed.
 */
void store_byte(MessageBuffer *mb, uint8_t byte);

/**
 * Set a byte in the message at the specified index.
 */
void set_byte(Message *m, int idx, uint8_t byte);
/**
 * Get a byte from the message at the specified index.
 */
uint8_t get_byte(Message *m, int idx);

/**
 * Set a word in the message at the specified index.
 */
void set_word(Message *m, int idx, uint16_t word);

/**
 * Set a word in the message at the specified index.
 */
uint16_t get_word(Message *m, int idx);


#ifdef __cplusplus
}
#endif

#endif // MESSAGE_H
