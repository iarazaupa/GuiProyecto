#include "HijaVentasAdmin.h"
#include "EstilosUI.h"

HijaVentasAdmin::HijaVentasAdmin(wxWindow *parent, Sistema *sistema)
	: BaseVentasAdmin(parent), m_sistema(sistema), m_padre(parent) {
	
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText90);
	EstilosUI::EstilizarTabla(m_GridVentasAdmin, true);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	Bind(wxEVT_CLOSE_WINDOW, &HijaVentasAdmin::AlCerrar, this);
	
	if (m_GridVentasAdmin->GetNumberRows() > 0) {
		m_GridVentasAdmin->DeleteRows(0, m_GridVentasAdmin->GetNumberRows());
	}
	
	vector<Venta> ventas = m_sistema->VerVentas();
	
	for (size_t i = 0; i < ventas.size(); i++) {
		int fila = m_GridVentasAdmin->GetNumberRows();
		m_GridVentasAdmin->AppendRows(1);
		
		vector<string> nombres = ventas[i].GetNombresProductos();
		vector<int> cantidades = ventas[i].GetCantidadesProductos();
		
		wxString strProductos, strCantidades;
		for (size_t j = 0; j < nombres.size(); j++) {
			if (j > 0) {
				strProductos += ", ";
				strCantidades += ", ";
			}
			strProductos += wxString(nombres[j]);
			if (j < cantidades.size()) {
				strCantidades += wxString::Format("%d", cantidades[j]);
			}
		}
		
		m_GridVentasAdmin->SetCellValue(fila, 0, wxString::Format("%d", ventas[i].GetID()));
		m_GridVentasAdmin->SetCellValue(fila, 1, strProductos.IsEmpty() ? "Sin productos" : strProductos);
		m_GridVentasAdmin->SetCellValue(fila, 2, strCantidades.IsEmpty() ? "0" : strCantidades);
		m_GridVentasAdmin->SetCellValue(fila, 3, wxString::Format("$%.2f", ventas[i].Gettotal()));
		m_GridVentasAdmin->SetCellValue(fila, 4, wxString(ventas[i].Getfecha()));
	}
	
	EstilosUI::AjustarTabla(m_GridVentasAdmin, {0, 2, 3});
	Layout();
}
void HijaVentasAdmin::AlCerrar(wxCloseEvent& event)
{
	m_padre->Enable();
	event.Skip();
}

HijaVentasAdmin::~HijaVentasAdmin() {
	
}

void HijaVentasAdmin::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

