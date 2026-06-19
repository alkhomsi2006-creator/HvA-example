#include "Controller.h"

#include "rs232.h"

#include <iostream>

extern "C" {
#include "message.h"
#include "sensor_messages.h"
}

static void _clear_message(Message *msg);
static void _send_message(int serialPort, Message *msg);


using namespace std;


Controller::Controller(int controller_nr, int serialPort,
                       ControllerListener* CL) {
  m_serialPort = serialPort;
  m_CL = CL;
  m_controller_nr = controller_nr;
  m_msgSeqNr = 0;
}

void Controller::Start(void)
{
  m_reader = thread(&Controller::ReadFromSerial, this);

  // Give the new thread some time to open the serial port
  this_thread::sleep_for(chrono::milliseconds(MESSAGES_IDLE_MS));
}

void Controller::Stop(void)
{
  m_keepReading = false;

  // Main thread will wait for the thread to finish its task
  m_reader.join();
}

void Controller::ReadFromSerial()
{
  unsigned char serialBuffer[4096];
  int n = 0;

  MessageBuffer *mbrx;
  Message *msg;

  mbrx = create_message_buffer(MESSAGE_LEN_ES);

  // Open com-poort
  int serialPortOpen = !RS232_OpenComport(m_serialPort, serialBaud,
                                          serialMode, 0);
  if (!serialPortOpen) {
    cout << "Cannot open COM port!" << endl;
    cout << "Note for Linux users: " << endl;
    cout << "COM17==/dev/ttyUSB0, ";
    cout << "COM18==/dev/ttyUSB1, ";
    cout << "COM19==/dev/ttyUSB2, ";
    cout << "COM20==/dev/ttyUSB3, " << endl;
    cout << "COM21==/dev/ttyUSB4, ";
    cout << "COM22==/dev/ttyUSB5, ";
    cout << "COM25==/dev/ttyACM0, ";
    cout << "COM26==/dev/ttyACM1. " << endl;
    m_keepReading = false;
  } else {
    cout << "Successfully opened the COM port." << endl;
    m_keepReading = true;
  }

  int msg_cnt;
  while (m_keepReading) {
    n = RS232_PollComport(m_serialPort, serialBuffer, SERIAL_MAX_BUF);
    serialBuffer[n] = '\0';
    if (n > 0) {
      for (int i = 0; i < n; i++) {
        store_byte(mbrx, serialBuffer[i]);
      }
    }
    msg_cnt = 0;
    while (message_available(mbrx)) {
      // Protection against DoS attack (too many messages at high frequency)
      // Only process message if we haven't been bombarded with messages..
      if (++msg_cnt <= MESSAGES_MAX_BURST) {
        msg = mbrx->message;

        if (msg->string[MSG_SENSOR_IDX] == 0x01) {
          // This was an ADC value
          // Create event
          ADCEvent event(m_CL);
          event.SetADCValue(get_word(msg, MSG_SENSOR_VALUE_IDX));
          event.SetEventObject(m_CL);
          event.setControllerNr(m_controller_nr);
          m_CL->AddPendingEvent(event);
        } else if (msg->string[MSG_SENSOR_IDX] == 0x02) {
          // This was an accelerometer value
          // Create event
          AccelerometerEvent event(m_CL);
          event.SetAccelerometerValues(get_word(msg, MSG_SENSOR_VALUE_IDX),
                                       get_word(msg, MSG_SENSOR_VALUE_IDX + 2),
                                       get_word(msg, MSG_SENSOR_VALUE_IDX + 4));
          event.SetEventObject(m_CL);
          event.setControllerNr(m_controller_nr);
          m_CL->AddPendingEvent(event);
        } else if (msg->string[MSG_SENSOR_IDX] == 0x03) {
          // Was this was a button press?
          uint8_t btn_idx_pressed = msg->string[MSG_SENSOR_VALUE_IDX];
          if (btn_idx_pressed) {
            // Create event
            ButtonPressEvent press_event(m_CL);
            press_event.SetButtonIndex(btn_idx_pressed);
            press_event.SetEventObject(m_CL);
            press_event.setControllerNr(m_controller_nr);
            m_CL->AddPendingEvent(press_event);
          }

          // Maybe there was (also) button release?
          uint8_t btn_idx_released = msg->string[MSG_SENSOR_VALUE_IDX + 1];
          if (btn_idx_released) {
            cout << "button release event" << endl;
            // Create event
            ButtonReleaseEvent release_event(m_CL);
            release_event.SetButtonIndex(btn_idx_released);
            release_event.SetEventObject(m_CL);
            release_event.setControllerNr(m_controller_nr);
            m_CL->AddPendingEvent(release_event);
          }
        }
      }

      // Message has been read, reset the message received flag to receive
      // next messages.
      set_message_read(mbrx);
    }

    if (msg_cnt > MESSAGES_MAX_BURST) {
      cout << "Reached maximum message burst, dropped ";
      cout << (msg_cnt - MESSAGES_MAX_BURST) << " messages" << endl;
    }

    // Give the user interface thread some slack
    this_thread::sleep_for(chrono::milliseconds(MESSAGES_IDLE_MS));
  }
}

void Controller::SetFreqADC(int freq)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ADC);
  // *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x1 (enable sensor)
  set_byte(msg, MSG_COMMAND_IDX,
           SENSOR_CMD_SUB_ADC_FREQ_gc | freq);

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

void Controller::SetFilterADC(bool filter)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ADC);

  if (filter) {
    // *   [c7-c4]==0x2 (filtering)    [c3-c0]==0x1 (enable filter, moving avg)
    set_byte(msg, MSG_COMMAND_IDX, SENSOR_CMD_SUB_ADC_FILTER_gc | 0x01);
  } else {
    // *   [c7-c4]==0x2 (filtering)    [c3-c0]==0x0 (disable filter, raw data)
    set_byte(msg, MSG_COMMAND_IDX, SENSOR_CMD_SUB_ADC_FILTER_gc | 0x00);
  }

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

void Controller::EnableADC(bool enable)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ADC);
  if (enable) {
    // *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x1 (enable sensor)
    set_byte(msg, MSG_COMMAND_IDX,
             SENSOR_CMD_SUB_ADC_ENABLE_gc | SENSOR_CMD_VAL_ADC_ENABLE_gc);
  } else {
    // *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x0 (disable sensor)
    set_byte(msg, MSG_COMMAND_IDX,
             SENSOR_CMD_SUB_ADC_ENABLE_gc | 0x0);
  }

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

void Controller::EnableAccelerometer(bool enable)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ACCELEROMETER);
  // *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x1 (enable sensor)
  if (enable) {
    set_byte(msg, MSG_COMMAND_IDX,
             SENSOR_CMD_SUB_ACC_ENABLE_gc | SENSOR_CMD_VAL_ACC_ENABLE_gc);
  } else {
    set_byte(msg, MSG_COMMAND_IDX,
             SENSOR_CMD_SUB_ACC_ENABLE_gc | 0x0);
  }

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

void Controller::SetFilterAccelerometer(bool filter)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ACCELEROMETER);

  if (filter) {
    // *   [c7-c4]==0x2 (filtering)    [c3-c0]==0x1 (enable filter, lpfilter)
    set_byte(msg, MSG_COMMAND_IDX, SENSOR_CMD_SUB_ACC_FILTER_gc | 0x01);
  } else {
    // *   [c7-c4]==0x2 (filtering)    [c3-c0]==0x0 (disable filter, raw data)
    set_byte(msg, MSG_COMMAND_IDX, SENSOR_CMD_SUB_ACC_FILTER_gc | 0x00);
  }

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

void Controller::SetFreqAccelerometer(int freq)
{
  Message *msg = (Message *) create_message(MESSAGE_LEN_PC);
  _clear_message(msg);

  msg->seq_nr = ++m_msgSeqNr;

  set_byte(msg, MSG_SENSOR_IDX, SENSOR_ID_ACCELEROMETER);
  set_byte(msg, MSG_COMMAND_IDX,
           SENSOR_CMD_SUB_ACC_FREQ_gc | freq);

  prepare_message(msg);
  _send_message(m_serialPort, msg);

  // Deallocate the bytes from the message string
  free(msg->string);
  free(msg);
}

static void _clear_message(Message *msg)
{
  for (int i=0; i<msg->message_length; i++) {
    msg->string[i] = 0;
  }
}

static void _send_message(int serialPort, Message *msg)
{
  for ( int i=0; i<msg->message_length; i++ ) {
    RS232_SendByte(serialPort, msg->string[i]);
  }
}
