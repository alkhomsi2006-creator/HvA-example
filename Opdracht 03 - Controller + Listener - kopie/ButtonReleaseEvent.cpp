#include "ButtonReleaseEvent.h"

#include <wx/wx.h>
#include <wx/event.h>
#include <wx/object.h>

IMPLEMENT_DYNAMIC_CLASS(ButtonReleaseEvent, wxEvent)
DEFINE_EVENT_TYPE(myEVT_BUTTON_RELEASE_RECEIVED)

ButtonReleaseEvent::ButtonReleaseEvent(wxEvtHandler *handler)
{
  SetEventType(myEVT_BUTTON_RELEASE_RECEIVED);
  SetEventObject(handler);
}

void ButtonReleaseEvent::SetButtonIndex(int idx)
{
  m_buttonIndex = idx;
}

int ButtonReleaseEvent::GetButtonIndex()
{
  return m_buttonIndex;
}
void ButtonReleaseEvent::setControllerNr(int nr) {
    m_controllerNr = nr;
}

int ButtonReleaseEvent::getControllerNr() {
    return m_controllerNr;
}
