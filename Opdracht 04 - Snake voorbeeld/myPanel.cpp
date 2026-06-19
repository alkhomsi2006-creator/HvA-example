#ifndef MY_PANEL
#define MY_PANEL


#include "ControllerListener.h"
#include "Controller.h"
#include "Snake.h"

#include "AccelerometerEvent.h"
#include "ButtonPressEvent.h"
#include "ButtonReleaseEvent.h"

#define RED 1
#define BLUE 2
#define GREEN 3

#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

#define INIT 0
#define PLAY 1
#define WIN 2
#define LOSE 3

#include <iostream>

const float s_refreshFreqx10  = 20;
const int s_refreshPeriod10Hz = 10000;
const float s_refreshPeriod   = (s_refreshPeriod10Hz / s_refreshFreqx10);

class Panel : public wxPanel, public ControllerListener{
    public:
        Panel(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size,long style);
        void OnPaintEvent(wxPaintEvent& event);
        void onTimer(wxTimerEvent &event);


        void OnLeftMouseButtonPressed( wxMouseEvent& event );
        void ADCValue(ADCEvent& event);
        void AccelerometerValue(AccelerometerEvent& event);
        void ButtonPressed(ButtonPressEvent& event);
        void ButtonReleased(ButtonReleaseEvent& event);
    private:
        wxTimer m_timer;
        int x;
        int y;

        int gameState=INIT;

        Snake& snake1;
        Snake& snake2;

        Controller& m_controller1;
        Controller& m_controller2;
};

Panel::Panel(wxWindow* parent,
         wxWindowID id,
         const wxPoint& pos,
         const wxSize& size,
         long style): 
         
         wxPanel(parent, id, pos, size, style), 
         ControllerListener(),
         snake1(*new Snake(RED)),
         snake2(*new Snake(BLUE)),
         m_controller1(*new Controller(0, 5, this)),
         m_controller2(*new Controller(0, 5, this))
{
    // For the wxAutoBufferedPaintDC to work, the background style *must* be
    // set to wxBG_STYLE_PAINT
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    wxPanel::Bind(wxEVT_LEFT_DOWN, &Panel::OnLeftMouseButtonPressed, this,
                GetId());    
    wxPanel::Bind(wxEVT_PAINT, &Panel::OnPaintEvent,this, GetId());
    m_timer.Bind(wxEVT_TIMER, &Panel::onTimer, this);
    
    if (!m_timer.Start(s_refreshPeriod)) {
        std::cerr << "ExampleFrame::InitController() timer failed" << std::endl;
    }

      x = size.GetWidth() / 2;
  y = size.GetHeight() / 2;

  // create two snakes with lenght 3

  snake1.addPoint(x - 20, y);
  snake1.addPoint(x - 20, y - 25);
  snake1.addPoint(x - 20, y - 50);

  snake2.addPoint(x + 20, y);
  snake2.addPoint(x + 20, y - 25);
  snake2.addPoint(x + 20, y - 50);

  // Start the controller

  m_controller1.Start();
  m_controller2.Start();
    
}

void Panel::OnPaintEvent(wxPaintEvent &event){
  wxAutoBufferedPaintDC dc(this);
  dc.Clear();

  switch (gameState) {
  case INIT:
    dc.DrawText("Welcome to Snake!", x - 100, y - 150);
    dc.DrawText("Druk op een knop om te beginnen!", x - 100, y - 100);

    break;
  case PLAY:
    snake1.paint(dc);
    snake2.paint(dc);

    break;
  }
}

void Panel::OnLeftMouseButtonPressed(wxMouseEvent &event) {
  cout << "Left mouseClick" << endl;
}
void Panel::onTimer(wxTimerEvent &event){
      switch (gameState) {
  case INIT:
    break;
  case PLAY:
    snake1.tick();
    snake2.tick();
    break;
  }

  Update();
  Refresh();
}
void Panel::ADCValue(ADCEvent& event){
    cout << "ADC values: !!!" << endl;
}
void Panel::AccelerometerValue(AccelerometerEvent& event){
    cout << "Accellerometer values: !!!" << endl;
}
void Panel::ButtonPressed(ButtonPressEvent& event){
    switch (gameState) {
  case INIT:
    gameState = PLAY;
    break;
  case PLAY:
    Snake &snake = (event.getControllerNr() == 0) ? snake1 : snake2;

    if (event.GetButtonIndex() == (1 << 0)) {
      // Down button
      snake.setDirection(SOUTH);

    } else if (event.GetButtonIndex() == (1 << 1)) {
      // Middle button

    } else if (event.GetButtonIndex() == (1 << 2)) {
      // Right button
      snake.setDirection(EAST);

    } else if (event.GetButtonIndex() == (1 << 3)) {
      // Top button
      snake.setDirection(NORTH);

    } else if (event.GetButtonIndex() == (1 << 4)) {
      // Left button
      snake.setDirection(WEST);
    }
    break;
  }

  Update();
  Refresh();
}
void Panel::ButtonReleased(ButtonReleaseEvent& event){
    cout << "SnakeCanvas::ButtonReleased" << endl;
}
#endif 