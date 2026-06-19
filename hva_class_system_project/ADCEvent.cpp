#include "ADCEvent.h"

#include <wx/wx.h>
#include <wx/event.h>
#include <wx/object.h>


IMPLEMENT_DYNAMIC_CLASS(ADCEvent, wxEvent)
DEFINE_EVENT_TYPE(myEVT_ADC_VALUE_RECEIVED)


ADCEvent::ADCEvent(wxEvtHandler *handler)
{
  m_adcValue = 0;
  SetEventType(myEVT_ADC_VALUE_RECEIVED);
  SetEventObject(handler);
}

void ADCEvent::SetADCValue(int16_t data)
{
  m_adcValue = data;
}

int16_t ADCEvent::GetADCValue()
{
  return m_adcValue;
}
void ADCEvent::setControllerNr(int nr){
    m_controllerNr = nr;
}
int ADCEvent::getControllerNr(){
    return m_controllerNr;
}
