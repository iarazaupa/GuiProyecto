#include "HijaAggProductoAdmin.h"
#include "Sistema.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaAggProductoAdmin::HijaAggProductoAdmin(wxWindow *parent, Sistema *sistema)
	: BaseAggProductoAdmin(parent), m_sistema(sistema), m_padre(parent) {
	
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText84);
	EstilosUI::EstilizarCombo(m_BoxCategorias);
	EstilosUI::EstilizarEtiqueta(m_staticText5, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText6, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText7, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText8, false, true);
	EstilosUI::EstilizarCampo(m_TextIDProducAdmin, "Ej: 101");
	EstilosUI::EstilizarCampo(m_TextNombreAdmin, "Nombre del producto");
	EstilosUI::EstilizarCampo(m_TextoPrecioAdmin, "Ej: 1500.00");
	EstilosUI::EstilizarCampo(m_TextStockAdmin, "Cantidad inicial");
	EstilosUI::EstilizarBotonPrimario(m_BotonAggAdmin, 150);
	EstilosUI::EstilizarBotonSutil(m_buttonVolver, 110);

	Bind(wxEVT_CLOSE_WINDOW, &HijaAggProductoAdmin::AlCerrar, this);
	vector<string> categorias = m_sistema->ObtenerCategorias();
	
	for(int i=0;i<categorias.size();i++) { 
		m_BoxCategorias->Append(categorias[i]);
	}
	Layout();
}

HijaAggProductoAdmin::~HijaAggProductoAdmin() {
	
}

void HijaAggProductoAdmin::ClickBotonAgg( wxCommandEvent& event )  {
	
	string categ = m_BoxCategorias->GetStringSelection().ToStdString();
	
	string nombre = m_TextNombreAdmin->GetValue().ToStdString();
	long id;
	double precio;
	long stock; 
	
	//verificaciones
	bool okID = m_TextIDProducAdmin->GetValue().ToLong(&id);
	bool okPrecio = m_TextoPrecioAdmin->GetValue().ToDouble(&precio);
	bool okStock = m_TextStockAdmin->GetValue().ToLong(&stock);
	
	if (!okID || !okStock || !okPrecio) {
		wxMessageBox("Ingrese valores numericos validos");
		return;
	}
	
	bool seGuardo = false;
	
	seGuardo = m_sistema->AgregarProductoAdmin(id,stock,nombre,categ,precio);
	
	if (!seGuardo) {
		wxMessageBox("No se pudo agregar el producto");
		return;
	}
	
	wxMessageBox("Producto agregado correctamente");
}
void HijaAggProductoAdmin::AlCerrar(wxCloseEvent& event)
{
	m_padre->Enable();
	event.Skip();
}

void HijaAggProductoAdmin::ClickVovler( wxCommandEvent& event )  {
	Close();
}

