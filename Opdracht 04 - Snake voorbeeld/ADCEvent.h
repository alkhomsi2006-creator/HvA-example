/*!
 * \name  ADCEvent.h
 * \brief Class that represents a new value event from the ADC.
 *
 * \author Caspar Treijtel
 */

#ifndef ADC_EVENT_H
#define ADC_EVENT_H

#include <wx/event.h>
#include <wx/wx.h>
#include <cstdint>

#define ID_ADC_EVENT_TYPE (wxID_HIGHEST + 1)

class ADCEvent : public wxEvent
{
private:
  int16_t m_adcValue;
  int m_controllerNr;

public:
  ADCEvent(wxEvtHandler *handler = (wxEvtHandler *) NULL);

  wxEvent *Clone() const { return new ADCEvent(*this); }

  /*
   * Upon receiving a new value from the ADC, it will be set
   * in this ADCEvent class.
   */
  void SetADCValue(int16_t data);

  /*
   * The event handler can call the GetADCValue function to retrieve
   * the new value from the ADC.
   */
  int16_t GetADCValue(void);

  void setControllerNr(int nr);

  int getControllerNr();

  DECLARE_DYNAMIC_CLASS(ADCEvent);
};

typedef void (wxEvtHandler::*ADCEventFunction)(ADCEvent&);

/*!
 * Sensor events and macros for handling them.
 */
BEGIN_DECLARE_EVENT_TYPES()
  DECLARE_EVENT_TYPE(myEVT_ADC_VALUE_RECEIVED, ID_ADC_EVENT_TYPE)
END_DECLARE_EVENT_TYPES()

/*!
 * Event macro definition
 */
#define EVT_ADC_VALUE_RECEIVED(fn)                                           \
  DECLARE_EVENT_TABLE_ENTRY(                                                 \
    myEVT_ADC_VALUE_RECEIVED,     /* Event type */                           \
    -1,                           /* identifier passed to the macro */       \
    -1,                           /* 2nd id, -1 means there is no 2nd id */  \
    (wxObjectEventFunction)       /* Event handler function (cast) */        \
    (ADCEventFunction) & fn,      /* Event handler function (cast) + func */ \
    (wxObject *) NULL),           /* User data (usually NULL) */

#endif // ADC_EVENT_H
