#ifndef HIJAAGGPRODUCTOADMIN_H
#define HIJAAGGPRODUCTOADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaAggProductoAdmin : public BaseAggProductoAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
protected:
	void ClickVovler( wxCommandEvent& event )  override;
	void ClickBotonAgg( wxCommandEvent& event )  override;
	void AlCerrar(wxCloseEvent& event);
	
public:
	HijaAggProductoAdmin(wxWindow *parent,Sistema *sistema);
	~HijaAggProductoAdmin();
};

#endif

