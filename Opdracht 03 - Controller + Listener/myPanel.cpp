#ifndef MY_PANEL
#define MY_PANEL


#include "ControllerListener.h"
#include "Controller.h"

#include "AccelerometerEvent.h"
#include "ButtonPressEvent.h"
#include "ButtonReleaseEvent.h"


#include <iostream>

const float s_refreshFreqx10  = 20;
const int s_refreshPeriod10Hz = 10000;
const float s_refreshPeriod   = (s_refreshPeriod10Hz / s_refreshFreqx10);

class Panel : public wxPanel, public ControllerListener{
    public:
        Panel(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size,long style);
        void OnPaintEvent(wxPaintEvent& event);
        void onTimer(wxTimerEvent &event);

        void ADCValue(ADCEvent& event);
        void AccelerometerValue(AccelerometerEvent& event);
        void ButtonPressed(ButtonPressEvent& event);
        void ButtonReleased(ButtonReleaseEvent& event);
    private:
        wxTimer m_timer;
        Controller& m_controller1;
};

Panel::Panel(wxWindow* parent,
         wxWindowID id,
         const wxPoint& pos,
         const wxSize& size,
         long style): 
         
         wxPanel(parent, id, pos, size, style), 
         ControllerListener(),
         m_controller1(*new Controller(0, 5, this))
{
    // For the wxAutoBufferedPaintDC to work, the background style *must* be
    // set to wxBG_STYLE_PAINT
    SetBackgroundStyle(wxBG_STYLE_PAINT);
        
    wxPanel::Bind(wxEVT_PAINT, &Panel::OnPaintEvent,this, GetId());

    m_timer.Bind(wxEVT_TIMER, &Panel::onTimer, this);
    if (!m_timer.Start(s_refreshPeriod)) {
        std::cerr << "ExampleFrame::InitController() timer failed" << std::endl;
    }

    m_controller1.Start();

        //Als je de Accelerometer aan of uit wil zetten gebruik dan de volgende functie:
    m_controller1.EnableAccelerometer(true);
    
}

void Panel::OnPaintEvent(wxPaintEvent &event){
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();
    dc.DrawText("Welcome to my game!",  10, 10);
    dc.DrawCircle(wxPoint(400,400),50);
}
void Panel::onTimer(wxTimerEvent &event){
    std::cout << "Timer!" << std::endl;
}
void Panel::ADCValue(ADCEvent& event){

}
void Panel::AccelerometerValue(AccelerometerEvent& event){
    std::cout << "De x waarde van de accelerometer= " << event.GetAccelerometerX() << std::endl;
}
void Panel::ButtonPressed(ButtonPressEvent& event){
    std::cout << "Button Nr Pressed: " << event.GetButtonIndex() << std::endl;
}
void Panel::ButtonReleased(ButtonReleaseEvent& event){
    std::cout << "Button Nr Released: " << event.GetButtonIndex() << std::endl;
}
#endif 