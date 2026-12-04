#ifndef HIJALISTCLIENTEADMIN_H
#define HIJALISTCLIENTEADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaListClienteAdmin : public BaseListClienteAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
	
protected:
	void ClickBotonVolver( wxCommandEvent& event )  override;
	void AlCerrar(wxCloseEvent& event);
	
public:
	HijaListClienteAdmin(wxWindow *parent, Sistema *sistema);
	~HijaListClienteAdmin();
};

#endif
