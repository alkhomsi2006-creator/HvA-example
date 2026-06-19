#include <atomic>
#include <thread>

#include "ControllerListener.h"

using namespace std;

class Controller {
public:
  Controller(int controller_nr, int serialPort, ControllerListener *CL);

  void Start(void);
  void Stop(void);

  // This is the function that will be called by the m_reader thread
  void ReadFromSerial();

  void EnableADC(bool enable);
  void SetFilterADC(bool filter);
  void SetFreqADC(int freq);
  void EnableAccelerometer(bool enable);
  void SetFilterAccelerometer(bool filter);
  void SetFreqAccelerometer(int freq);

private:
  int m_serialPort;

  // The m_reader thread will keep reading from the serial port until
  // the program stops. This way, the main thread will only have to
  // focus on responding to events and drawing the user interface.
  thread m_reader;
  // The thread will keep reading until m_keepReading is false.
  atomic<bool> m_keepReading;

  ControllerListener *m_CL;
  int m_controller_nr;
  int m_msgSeqNr;
};
