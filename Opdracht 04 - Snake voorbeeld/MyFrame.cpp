
// for all others, include the necessary headers (this file is usually all you
// need because it includes almost all "standard" wxWidgets headers)

#ifndef MY_FRAME
#define MY_FRAME

class MyFrame : public wxFrame
{
public:
    MyFrame();
    
 
private:
    Panel* m_panel;
    wxTimer m_timer;
};

MyFrame::MyFrame(): wxFrame(NULL, wxID_ANY, "Hello World")
{
    
    m_panel = new Panel(this, wxID_ANY, wxDefaultPosition, wxSize( 500,400 ), wxTAB_TRAVERSAL);
    wxBoxSizer* bSizer;
	bSizer = new wxBoxSizer( wxVERTICAL );
    bSizer->Add( m_panel, 1, wxEXPAND | wxALL, 5 );

    this->SetSizer( bSizer );
	this->SetClientSize(wxSize(800, 600));
    this->Layout();
    this->Centre( wxBOTH );
 
}

#endif //
