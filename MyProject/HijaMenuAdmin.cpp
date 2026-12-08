#include "HijaMenuAdmin.h"
#include "Producto.h"
#include <wx/string.h>
#include "HijaAggClienteAdmin.h"
#include "HijaListClienteAdmin.h"
#include "HijaAggProductoAdmin.h"
#include "HijaListProdAdmin.h"
#include "HijaPrincipal.h"
#include "HijaEditarProducto.h"
#include "HijaQuitarProductoAdmin.h"
#include "HijaVentasAdmin.h"
#include "EstilosUI.h"

HijaMenuAdmin::HijaMenuAdmin(Sistema *sistema)
	: BaseMenuAdmin(nullptr), m_sistema(sistema)
{
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText75);
	EstilosUI::EstilizarSubtitulo(m_staticText76);
	EstilosUI::EstilizarSubtitulo(m_staticText77);
	EstilosUI::EstilizarTabla(m_gridVentasDelMes, true);
	EstilosUI::EstilizarTabla(m_gridProductoStockBajo, true);
	EstilosUI::EstilizarBotonPrimario(m_BotonAggProdAdmin, 145);
	EstilosUI::EstilizarBotonSecundario(m_BotonAggClienteAdmin, 140);
	EstilosUI::EstilizarBotonSecundario(m_BotonVerListClienteAdmin, 145);
	EstilosUI::EstilizarBotonSecundario(m_BotonVerListProdAdmin, 150);
	EstilosUI::EstilizarBotonSecundario(m_BotonEditarProductoAdmin, 140);
	EstilosUI::EstilizarBotonSecundario(m_BotonVerVentasAdmin, 130);
	EstilosUI::EstilizarBotonPeligro(m_BotonQuitarProdAdmin, 145, false);
	EstilosUI::EstilizarBotonSutil(m_BotonMenuPrincipalAdmin, 140);

	//Grilla de Stock Bajo
	vector<Producto> GrillaStockBajo = m_sistema->StockBajo();
	
	for (int i = 0; i < GrillaStockBajo.size(); i++)
	{
		Producto p = GrillaStockBajo[i];
		
		m_gridProductoStockBajo->AppendRows(1);
		m_gridProductoStockBajo->SetCellValue(i, 0, wxString::Format("%d", p.GetID()));
		m_gridProductoStockBajo->SetCellValue(i, 1, wxString(p.GetNombre()));
		m_gridProductoStockBajo->SetCellValue(i, 2, wxString::Format("%.2f", p.GetPrecio()));
		m_gridProductoStockBajo->SetCellValue(i, 3, wxString::Format("%d", p.GetStock()));
	}
	
	//Grilla de Ventas del Mes
	int contadorMeses[12] = {0};
	double totalDineroMeses[12] = {0};
	
	m_sistema->cantidadVentasMes(contadorMeses, totalDineroMeses);
	
	const string nombreMeses[12] = {
		"Enero","Febrero","Marzo","Abril",
			"Mayo","Junio","Julio","Agosto",
			"Septiembre","Octubre","Noviembre","Diciembre"
	};
	
	for (int i = 0; i < 12; i++)
	{
		if (contadorMeses[i] > 0)
		{
			int fila = m_gridVentasDelMes->GetNumberRows();
			
			m_gridVentasDelMes->AppendRows(1);
			
			m_gridVentasDelMes->SetCellValue(fila, 0, wxString::Format("%d", fila + 1));
			m_gridVentasDelMes->SetCellValue(fila, 1, nombreMeses[i]);
			m_gridVentasDelMes->SetCellValue(fila, 2, wxString::Format("%.2f", totalDineroMeses[i]));
		}
	}
	EstilosUI::AjustarTabla(m_gridVentasDelMes, {0, 2});
	EstilosUI::AjustarTabla(m_gridProductoStockBajo, {0, 2, 3}, 3, 5);
	m_BotonVerVentasAdmin->Bind(wxEVT_BUTTON, &HijaMenuAdmin::ClickBotonVerVentas, this);
	Layout();
}

HijaMenuAdmin::~HijaMenuAdmin() {
	
}

void HijaMenuAdmin::ClickBotonAgregarCliente( wxCommandEvent& event )  {
	HijaAggClienteAdmin *win = new HijaAggClienteAdmin(this, m_sistema);
	
	this->Disable();
	win->Show();;
}

void HijaMenuAdmin::ClickBotonVerListaClientes( wxCommandEvent& event )  {
	HijaListClienteAdmin *win = new HijaListClienteAdmin(this, m_sistema);
	
	this->Disable();
	win->Show();;
}

void HijaMenuAdmin::ClickBotonAggProducto( wxCommandEvent& event )  {
	HijaAggProductoAdmin *win = new HijaAggProductoAdmin(this, m_sistema);
	
	this->Disable();
	win->Show();
}

void HijaMenuAdmin::ClickBotonListaProductos( wxCommandEvent& event )  {
	HijaListProdAdmin *win = new HijaListProdAdmin(this, m_sistema);
	this->Disable();
	win->Show();
}

void HijaMenuAdmin::ClickBotonEditarProducto( wxCommandEvent& event )  {
	HijaEditarProducto *win = new HijaEditarProducto(this,m_sistema);
	this->Disable();
	win->Show();
}

void HijaMenuAdmin::ClickBtnMenuPrin( wxCommandEvent& event )  {
	HijaPrincipal *win = new HijaPrincipal(m_sistema);
	win->Show();
	this->Close();
}

void HijaMenuAdmin::ClickBotonQuitarProducto( wxCommandEvent& event )  {
	HijaQuitarProductoAdmin *win = new HijaQuitarProductoAdmin(this, m_sistema);
	
	this->Disable();
	win->Show();
}

void HijaMenuAdmin::ClickBotonVerVentas( wxCommandEvent& event ) {
	HijaVentasAdmin *win = new HijaVentasAdmin(this, m_sistema);
	
	this->Disable();
	win->Show();
}


