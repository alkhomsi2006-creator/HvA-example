/*!
 * \name  AccelerometerEvent.h
 * \brief Class that represents a new value event from the accelerometer.
 *
 * \author Caspar Treijtel
 */

#ifndef ACCELEROMETER_EVENT_H
#define ACCELEROMETER_EVENT_H

#include <wx/wx.h>
#include <cstdint>

#define ID_ACC_EVENT_TYPE (wxID_HIGHEST + 2)

class AccelerometerEvent : public wxEvent
{
private:
  int16_t m_accelerometerX;
  int16_t m_accelerometerY;
  int16_t m_accelerometerZ;

  int m_controllerNr;

public:
  AccelerometerEvent(wxEvtHandler *handler = (wxEvtHandler *) NULL);

  wxEvent *Clone() const { return new AccelerometerEvent(*this); }

  /*
   * Upon receiving new values from the accelerometer, they will be set
   * in this AccelerometerEvent class. The values are the XOUT, YOUT and
   * ZOUT values from the accelerometer.
   */
  void SetAccelerometerValues(int16_t x, int16_t y, int16_t z);

  /*
   * The event handler can call the GetAccelerometerX function to retrieve
   * the new XOUT value from the accelerometer.
   */
  int16_t GetAccelerometerX(void);

  /*
   * The event handler can call the GetAccelerometerX function to retrieve
   * the new YOUT value from the accelerometer.
   */
  int16_t GetAccelerometerY(void);

  /*
   * The event handler can call the GetAccelerometerX function to retrieve
   * the new ZOUT value from the accelerometer.
   */
  int16_t GetAccelerometerZ(void);

  void setControllerNr(int nr);

  int getControllerNr();

  DECLARE_DYNAMIC_CLASS(AccelerometerEvent);
};

typedef void (wxEvtHandler::*AccelerometerEventFunction)(AccelerometerEvent&);

/*!
 * Sensor events and macros for handling them.
 */
BEGIN_DECLARE_EVENT_TYPES()
  DECLARE_EVENT_TYPE(myEVT_ACC_VALUE_RECEIVED, ID_ACC_EVENT_TYPE)
END_DECLARE_EVENT_TYPES()

/*!
 * Event macro definition
 */
#define EVT_ACC_VALUE_RECEIVED(fn)                                           \
  DECLARE_EVENT_TABLE_ENTRY(                                                 \
    myEVT_ACC_VALUE_RECEIVED,     /* Event type */                           \
    -1,                           /* identifier passed to the macro */       \
    -1,                           /* 2nd id, -1 means there is no 2nd id */  \
    (wxObjectEventFunction)       /* Event handler function (cast) */        \
    (AccelerometerEventFunction) & fn, /* Event handler (cast) + func */     \
    (wxObject *) NULL),           /* User data (usually NULL) */

#endif // ACCELEROMETER_EVENT_H
