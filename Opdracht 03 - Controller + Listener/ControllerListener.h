/*!
 * \name  Controller.h
 * \brief Class for the representation of an Xmega controller.
 *        The class offers member functions that control the sensors
 *        through commands and the class offers event handler functions
 *        that are called upon received messages from the Xmega.
 *
 * \author Caspar Treijtel
 */

#ifndef CONTROLLER_LISTENER_H
#define CONTROLLER_LISTENER_H

#include <atomic>
#include <thread>

#include <wx/event.h>
#include <wx/wx.h>

#include "ADCEvent.h"
#include "AccelerometerEvent.h"
#include "ButtonPressEvent.h"
#include "ButtonReleaseEvent.h"



const int serialBaud = 57600;
const char serialMode[] = "8N1";
const int MESSAGES_IDLE_MS = 30;
const int MESSAGES_MAX_BURST = 3;
const int SERIAL_MAX_BUF = 256;


class ControllerListener : public wxEvtHandler
{
public:
  ControllerListener() : wxEvtHandler() {

    m_msgSeqNr = 0;

  }

  // These member functions are virtual, meaning that they
  // can (and should in this case) be overriden in a sub class
  virtual void ADCValue(ADCEvent& event) = 0;
  virtual void AccelerometerValue(AccelerometerEvent& event) = 0;
  virtual void ButtonPressed(ButtonPressEvent& event) = 0;
  virtual void ButtonReleased(ButtonReleaseEvent& event) = 0;


protected:
  // The m_reader thread will keep reading from the serial port until
  // the program stops. This way, the main thread will only have to
  // focus on responding to events and drawing the user interface.
  std::thread m_reader;
  // The thread will keep reading until m_keepReading is false.
  std::atomic<bool> m_keepReading;

  int m_msgSeqNr;

  int m_serialPortList[10];
  int m_serialPortCounter = 0;
  int m_serialPortCNT = 0;
  wxDECLARE_EVENT_TABLE();
};

#endif // CONTROLLER_LISTENER_H
