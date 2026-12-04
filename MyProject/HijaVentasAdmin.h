#ifndef HIJAVENTASADMIN_H
#define HIJAVENTASADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaVentasAdmin : public BaseVentasAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
protected:
	void ClickBotonVolver( wxCommandEvent& event )  override;
	void AlCerrar(wxCloseEvent& event);
public:
	HijaVentasAdmin(wxWindow *parent,Sistema *sistema);
	~HijaVentasAdmin();
};

#endif
