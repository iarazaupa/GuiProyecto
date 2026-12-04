#ifndef HIJAAGGCLIENTEADMIN_H
#define HIJAAGGCLIENTEADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaAggClienteAdmin : public BaseAggClienteAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
	
protected:
	void ClickBotonVolver( wxCommandEvent& event )  override;
	void ClickBtnAggClienteAdmin(wxCommandEvent& event) override;
	void AlCerrar(wxCloseEvent& event);
	
public:
	HijaAggClienteAdmin(wxWindow *parent, Sistema *sistema);
	~HijaAggClienteAdmin();
};

#endif
