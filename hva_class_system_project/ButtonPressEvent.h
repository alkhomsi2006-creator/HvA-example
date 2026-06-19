/*!
 * \name  ButtonPressEvent.h
 * \brief Class that represents a button press event from a button.
 *
 * \author Caspar Treijtel
 */

#ifndef BUTTON_PRESS_EVENT_H
#define BUTTON_PRESS_EVENT_H

#include <wx/event.h>
#include <wx/wx.h>

#define ID_BUTTON_PRESS_EVENT_TYPE (wxID_HIGHEST + 3)

class ButtonPressEvent : public wxEvent
{
private:
  int m_buttonIndex = 0;
  int m_controllerNr = 0;

public:
  ButtonPressEvent(wxEvtHandler *win = (wxEvtHandler *) NULL);

  wxEvent *Clone() const { return new ButtonPressEvent(*this); }

  /*
   * Upon receiving a button press event from the Xmega, this
   * function can be called to set the button index in this
   * ButtonPressEvent class.
   */
  void SetButtonIndex(int idx);

  /*
   * The event handler can call the GetButtonIndex function to retrieve
   * the index of the button that was pressed.
   */
  int GetButtonIndex(void);

  void setControllerNr(int nr);
  int getControllerNr(void);

  DECLARE_DYNAMIC_CLASS(ButtonPressEvent);
};

typedef void (wxEvtHandler::*ButtonPressedFunction)(ButtonPressEvent&);

/*!
 * Sensor events and macros for handling them.
 */
BEGIN_DECLARE_EVENT_TYPES()
  DECLARE_EVENT_TYPE(myEVT_BUTTON_PRESS_RECEIVED, ID_BUTTON_PRESS_EVENT_TYPE)
END_DECLARE_EVENT_TYPES()

/*!
 * Event macro definition
 */
#define EVT_BUTTON_PRESS_RECEIVED(fn)                                        \
  DECLARE_EVENT_TABLE_ENTRY(                                                 \
    myEVT_BUTTON_PRESS_RECEIVED,  /* Event type */                           \
    -1,                           /* identifier passed to the macro */       \
    -1,                           /* 2nd id, -1 means there is no 2nd id */  \
    (wxObjectEventFunction)       /* Event handler function (cast) */        \
    (ButtonPressedFunction) & fn, /* Event handler function (cast) + func */ \
    (wxObject *) NULL),           /* User data (usually NULL) */

#endif // BUTTON_PRESS_EVENT_H
