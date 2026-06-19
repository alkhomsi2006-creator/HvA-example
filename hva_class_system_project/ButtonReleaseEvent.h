/*!
 * \name  ButtonReleaseEvent.h
 * \brief Class that represents a button release event from a button.
 *
 * \author Caspar Treijtel
 */

#ifndef BUTTON_RELEASE_EVENT_H
#define BUTTON_RELEASE_EVENT_H

#include <wx/event.h>
#include <wx/wx.h>

#define ID_BUTTON_RELEASE_EVENT_TYPE (wxID_HIGHEST + 4)

class ButtonReleaseEvent : public wxEvent
{
private:
  int m_buttonIndex = 0;
  int m_controllerNr = 0;

public:
  ButtonReleaseEvent(wxEvtHandler *win = (wxEvtHandler *) NULL);

  wxEvent *Clone() const { return new ButtonReleaseEvent(*this); }

  /*
   * Upon receiving a button release event from the Xmega, this
   * function can be called to set the button index in this
   * ButtonReleaseEvent class.
   */
  void SetButtonIndex(int idx);

  /*
   * The event handler can call the GetButtonIndex function to retrieve
   * the index of the button that was released.
   */
  int GetButtonIndex(void);
  
  void setControllerNr(int nr);
  int getControllerNr(void);

  DECLARE_DYNAMIC_CLASS(ButtonReleaseEvent);
};

typedef void (wxEvtHandler::*ButtonReleasedFunction)(ButtonReleaseEvent&);

/*!
 * Sensor events and macros for handling them.
 */
BEGIN_DECLARE_EVENT_TYPES()
  DECLARE_EVENT_TYPE(myEVT_BUTTON_RELEASE_RECEIVED, ID_BUTTON_RELEASE_EVENT_TYPE)
END_DECLARE_EVENT_TYPES()

/*!
 * Event macro definition
 */
#define EVT_BUTTON_RELEASE_RECEIVED(fn)                                      \
  DECLARE_EVENT_TABLE_ENTRY(                                                 \
    myEVT_BUTTON_RELEASE_RECEIVED,/* Event type */                           \
    -1,                           /* identifier passed to the macro */       \
    -1,                           /* 2nd id, -1 means there is no 2nd id */  \
    (wxObjectEventFunction)       /* Event handler function (cast) */        \
    (ButtonReleasedFunction) & fn,/* Event handler function (cast) + func */ \
    (wxObject *) NULL),           /* User data (usually NULL) */

#endif // BUTTON_RELEASE_EVENT_H
