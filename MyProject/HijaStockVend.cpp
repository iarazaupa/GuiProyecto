#include "HijaStockVend.h"
#include "HijaMenuPrincipalVend.h"
#include "Sistema.h"
#include "EstilosUI.h"


HijaStockVend::HijaStockVend(Sistema *sistema) : BaseStockVend(nullptr), m_sistema(sistema) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText3);
	EstilosUI::EstilizarTabla(m_TablaStockVend, true);
	EstilosUI::EstilizarBotonSutil(m_BotonVolverStockVend, 110);

	vector<Producto> GrillaStock;
	bool seGuardo = m_sistema->ListarProductos(GrillaStock);
	
	
	for (int i = 0; i < GrillaStock.size(); i++)
	{
		Producto p = GrillaStock[i];
		
		m_TablaStockVend->AppendRows(1);
		m_TablaStockVend->SetCellValue(i, 0, wxString::Format("%d", p.GetID()));
		m_TablaStockVend->SetCellValue(i, 1, wxString(p.GetNombre()));
		m_TablaStockVend->SetCellValue(i, 2, wxString(p.GetCategoria()));
		m_TablaStockVend->SetCellValue(i, 3, wxString::Format("%.2f", p.GetPrecio()));
		m_TablaStockVend->SetCellValue(i, 4, wxString::Format("%d", p.GetStock()));
	}
	EstilosUI::AjustarTabla(m_TablaStockVend, {0, 3, 4}, 4, 5);
	Layout();
}

HijaStockVend::~HijaStockVend() {
	
}

void HijaStockVend::ClickBotonVolverStockVend( wxCommandEvent& event )  {
	Close();
}

