#ifndef MY_PANEL
#define MY_PANEL

#include "ControllerListener.h"
#include "Controller.h"

#include "AccelerometerEvent.h"
#include "ButtonPressEvent.h"
#include "ButtonReleaseEvent.h"
#include "Game.h"

#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <iostream>

const float s_refreshFreqx10  = 20;
const int s_refreshPeriod10Hz = 10000;
const float s_refreshPeriod   = (s_refreshPeriod10Hz / s_refreshFreqx10);

class Panel : public wxPanel, public ControllerListener {
public:
    Panel(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    ~Panel();

    void OnPaintEvent(wxPaintEvent& event);
    void onTimer(wxTimerEvent& event);

    void ADCValue(ADCEvent& event);
    void AccelerometerValue(AccelerometerEvent& event);
    void ButtonPressed(ButtonPressEvent& event);
    void ButtonReleased(ButtonReleaseEvent& event);

private:
    wxTimer m_timer;
    Controller& m_controller1;
    Game m_game;
};

Panel::Panel(wxWindow* parent,
             wxWindowID id,
             const wxPoint& pos,
             const wxSize& size,
             long style)
    : wxPanel(parent, id, pos, size, style),
      ControllerListener(),
      m_timer(this),
      m_controller1(*new Controller(0, 5, this)),
      m_game()
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    wxPanel::Bind(wxEVT_PAINT, &Panel::OnPaintEvent, this, GetId());
    m_timer.Bind(wxEVT_TIMER, &Panel::onTimer, this);

    if (!m_timer.Start(s_refreshPeriod)) {
        std::cerr << "Timer starten lukt niet" << std::endl;
    }

    m_game.starten();
    m_controller1.Start();
    m_controller1.EnableAccelerometer(true);
}

Panel::~Panel() {
    m_controller1.Stop();
    delete &m_controller1;
}

void Panel::OnPaintEvent(wxPaintEvent& event) {
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();
    m_game.draw(dc);
}

void Panel::onTimer(wxTimerEvent& event) {
    m_game.updaten();
    Refresh();
}

void Panel::ADCValue(ADCEvent& event) {
}

void Panel::AccelerometerValue(AccelerometerEvent& event) {
    std::cout << "De x waarde van de accelerometer = "
              << event.GetAccelerometerX() << std::endl;
}

void Panel::ButtonPressed(ButtonPressEvent& event) {
    int buttonIndex = event.GetButtonIndex();
    std::cout << "Button Nr Pressed: " << buttonIndex << std::endl;

    // Linker knop. Bij sommige boards is dit index 1, bij andere boards bit 0.
    if (buttonIndex == 1 || (buttonIndex & 0x01)) {
        m_game.movePlayer('L');
    }

    // Extra knoppen voor testen.
    if (buttonIndex == 2 || (buttonIndex & 0x02)) {
        m_game.movePlayer('R');
    }
    if (buttonIndex == 4 || (buttonIndex & 0x04)) {
        m_game.movePlayer('U');
    }
    if (buttonIndex == 8 || (buttonIndex & 0x08)) {
        m_game.movePlayer('D');
    }

    Refresh();
}

void Panel::ButtonReleased(ButtonReleaseEvent& event) {
    std::cout << "Button Nr Released: " << event.GetButtonIndex() << std::endl;
}

#endif
