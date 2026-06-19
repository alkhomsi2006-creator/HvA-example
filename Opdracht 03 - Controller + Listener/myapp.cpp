/**
 * programma  : myApp.cpp
 * auteur     : 
 * Doel       : 
 */

#ifndef MY_APP
#define MY_APP

#include <wx/wx.h>
#include <wx/dcbuffer.h>


#include "myPanel.cpp"
#include "myFrame.cpp"

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
    MyFrame *frame = new MyFrame();
    frame->Show(true);
    return true;
}

#endif // BUTTON_RELEASE_EVENT_H
