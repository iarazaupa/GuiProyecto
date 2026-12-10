#ifndef HIJAAGGPRODUCTOADMIN_H
#define HIJAAGGPRODUCTOADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaAggProductoAdmin : public BaseAggProductoAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
	int m_idObservadorCategorias = -1;
protected:
	void ClickVovler( wxCommandEvent& event )  override;
	void ClickBotonAgg( wxCommandEvent& event )  override;
	void AlCerrar(wxCloseEvent& event);
	
public:
	HijaAggProductoAdmin(wxWindow *parent,Sistema *sistema);
	void CargarCategorias();
	~HijaAggProductoAdmin();
};

#endif

