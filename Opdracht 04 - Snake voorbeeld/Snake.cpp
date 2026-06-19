#include "Snake.h"

#define RED 1
#define BLUE 2
#define GREEN 3

#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

using namespace std;

Snake::Snake(int color){

  //pointList.push_back(wxPoint(x, y));

  if (color == RED) {

    m_pen = wxPen(*wxRED, 2);
  }
  else {
    if(color == BLUE){
      m_pen = wxPen(*wxBLUE, 2);
    } else {
      m_pen = wxPen(*wxGREEN, 2);
    }
  }
}

void Snake::paint(wxAutoBufferedPaintDC& dc){

  std::list<wxPoint>::iterator point;

  for (point = pointList.begin(); point != pointList.end(); point++) {

    dc.SetPen(m_pen);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawCircle(*point, 5 );
  }
}

wxPoint Snake::getLastPoint(){
  return pointList.back();
}

void Snake::addPoint(int x, int y){

  pointList.push_back(wxPoint(x, y));

}
void Snake::removePoint(){

  pointList.pop_front();

}
void Snake::setDirection(int direction){
  m_direction = direction;
}
void Snake::tick(){
  wxPoint point = getLastPoint();

  int x = point.x;
  int y = point.y;

  if (m_direction == SOUTH) {
    // Down button
    y += 25;

  } else if (m_direction == (1 << 1)) {
    // Middle button
    x += 0;
  } else if (m_direction == EAST) {
    // Right button

    x += 25;
  } else if (m_direction == NORTH) {
    // Top button

    y -= 25;
  } else if (m_direction== WEST) {
    // Left button
    x -= 25;
  }
  addPoint(x, y);
  removePoint();
}
