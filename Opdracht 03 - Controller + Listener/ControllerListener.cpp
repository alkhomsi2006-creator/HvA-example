#include "ControllerListener.h"


wxBEGIN_EVENT_TABLE(ControllerListener, wxEvtHandler)
EVT_ADC_VALUE_RECEIVED(ControllerListener::ADCValue)
EVT_ACC_VALUE_RECEIVED(ControllerListener::AccelerometerValue)
EVT_BUTTON_PRESS_RECEIVED(ControllerListener::ButtonPressed)
EVT_BUTTON_RELEASE_RECEIVED(ControllerListener::ButtonReleased)
wxEND_EVENT_TABLE()
