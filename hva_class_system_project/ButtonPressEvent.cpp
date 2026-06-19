#include "ButtonPressEvent.h"

#include <wx/wx.h>
#include <wx/event.h>
#include <wx/object.h>

IMPLEMENT_DYNAMIC_CLASS(ButtonPressEvent, wxEvent)
DEFINE_EVENT_TYPE(myEVT_BUTTON_PRESS_RECEIVED)

ButtonPressEvent::ButtonPressEvent(wxEvtHandler *handler)
{
  SetEventType(myEVT_BUTTON_PRESS_RECEIVED);
  SetEventObject(handler);
}

void ButtonPressEvent::SetButtonIndex(int idx)
{
  m_buttonIndex = idx;
}

int ButtonPressEvent::GetButtonIndex()
{
  return m_buttonIndex;
}

void ButtonPressEvent::setControllerNr(int nr) {
    m_controllerNr = nr;
}

int ButtonPressEvent::getControllerNr() {
    return m_controllerNr;
}
