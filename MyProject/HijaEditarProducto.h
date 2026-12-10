#ifndef HIJAEDITARPRODUCTO_H
#define HIJAEDITARPRODUCTO_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaEditarProducto : public BaseEditarProducto {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
	
	int m_idProductoSeleccionado = -1;
	int m_idObservadorCategorias = -1;
protected:
	void ClickBotonVolver( wxCommandEvent& event )  override;
	void AlCerrar(wxCloseEvent& event);
	void ClickBotonGuardar( wxCommandEvent& event )  override;
	void ClickEnFila( wxGridEvent& event )  override;
	
public:
	HijaEditarProducto(wxWindow *parent,Sistema *sistema);
	void CargarCategorias();
	void CargarTabla();
	
	~HijaEditarProducto();
};

#endif

