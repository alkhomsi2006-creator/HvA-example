#include <wx/dcbuffer.h>
#include <list>

class Snake{
public:
  Snake(int color);
  void paint(wxAutoBufferedPaintDC& dc);
  wxPoint getLastPoint();
  void addPoint(int x, int y);
  void removePoint();
  void setDirection(int direction);
  void tick();

private:
  std::list<wxPoint> pointList;
  wxPen m_pen;
  int m_direction = 0;;
};
