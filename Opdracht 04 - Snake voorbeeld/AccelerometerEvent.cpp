#include "AccelerometerEvent.h"

#include <wx/wx.h>
#include <wx/event.h>
#include <wx/object.h>

IMPLEMENT_DYNAMIC_CLASS(AccelerometerEvent, wxEvent)
DEFINE_EVENT_TYPE(myEVT_ACC_VALUE_RECEIVED)

AccelerometerEvent::AccelerometerEvent(wxEvtHandler *handler)
{
  m_accelerometerX = 0;
  m_accelerometerY = 0;
  m_accelerometerZ = 0;
  SetEventType(myEVT_ACC_VALUE_RECEIVED);
  SetEventObject(handler);
}

void AccelerometerEvent::SetAccelerometerValues(int16_t x, int16_t y, int16_t z)
{
  m_accelerometerX = x;
  m_accelerometerY = y;
  m_accelerometerZ = z;
}

int16_t AccelerometerEvent::GetAccelerometerX()
{
  return m_accelerometerX;
}

int16_t AccelerometerEvent::GetAccelerometerY()
{
  return m_accelerometerY;
}

int16_t AccelerometerEvent::GetAccelerometerZ()
{
  return m_accelerometerZ;
}

void AccelerometerEvent::setControllerNr(int nr){
    m_controllerNr = nr;
}
int AccelerometerEvent::getControllerNr(){
    return m_controllerNr;
}
