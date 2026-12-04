#ifndef HIJAQUITARPRODUCTOADMIN_H
#define HIJAQUITARPRODUCTOADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaQuitarProductoAdmin : public BaseQuitarProductoAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
	int m_idProductoSeleccionado;
	void CargarTabla();
protected:
	void ClickEnCelda(wxGridEvent& event) override;
	void ClickBotonEliminar(wxCommandEvent& event) override;
	void AlCerrar(wxCloseEvent& event);
	void ClickBotonVolver(wxCommandEvent& event);
public:
	HijaQuitarProductoAdmin(wxWindow *parent,Sistema *sistema);
	~HijaQuitarProductoAdmin();
};

#endif

