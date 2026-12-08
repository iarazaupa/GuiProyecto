#include "HijaMVQuitarProd.h"
#include "wxfb_project.h"
#include "Venta.h"
#include "Sistema.h"
#include "Producto.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaMVQuitarProd::HijaMVQuitarProd(wxWindow *parent, Sistema *sistema, Venta *venta) : BaseMVQuitarProd(parent),m_sistema(sistema),m_venta(venta){
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText15);
	EstilosUI::EstilizarEtiqueta(m_staticText16, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText19, false, true);
	EstilosUI::EstilizarCampo(m_textIDQuitarProdVend, "ID del producto", 150);
	EstilosUI::EstilizarCampo(m_textCantQuitarProdVend, "Cantidad", 150);
	EstilosUI::EstilizarTabla(m_TablaQuitarProdVend, true);
	EstilosUI::EstilizarBotonPeligro(m_BotonEliminarQuitProdVend, 140, true);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	CargarGrilla();
	Layout();
}

HijaMVQuitarProd::~HijaMVQuitarProd() {
	
}

void HijaMVQuitarProd::CargarGrilla() {
	if (m_TablaQuitarProdVend->GetNumberRows() > 0) {
		m_TablaQuitarProdVend->DeleteRows(0, m_TablaQuitarProdVend->GetNumberRows());
	}
	
	if (m_venta == nullptr) return;
	
	vector<DetalleVenta> detalles = m_venta->GetDetalles();
	
	for(size_t i=0;i<detalles.size();i++) { 
		Producto *p = detalles[i].GetProducto();
		if (p == nullptr) continue;
		
		int fila = m_TablaQuitarProdVend->GetNumberRows();
		m_TablaQuitarProdVend->AppendRows(1);
		
		m_TablaQuitarProdVend->SetCellValue(fila, 0, wxString::Format("%d", p->GetID()));
		m_TablaQuitarProdVend->SetCellValue(fila, 1, wxString(p->GetNombre()));
		m_TablaQuitarProdVend->SetCellValue(fila, 2, wxString::Format("%.2f", p->GetPrecio()));
		m_TablaQuitarProdVend->SetCellValue(fila, 3, wxString::Format("%d", detalles[i].GetCantidad()));
	}
	EstilosUI::AjustarTabla(m_TablaQuitarProdVend, {0, 2, 3});
}

void HijaMVQuitarProd::ClickEnCelda( wxGridEvent& event )  {
	int fila = event.GetRow();
	if (fila < 0 || fila >= m_TablaQuitarProdVend->GetNumberRows()) return;
	
	m_textIDQuitarProdVend->SetValue(m_TablaQuitarProdVend->GetCellValue(fila, 0));
	event.Skip();
}

void HijaMVQuitarProd::ClickBotonEliminar( wxCommandEvent& event )  {
	if (m_sistema == nullptr || m_venta == nullptr) {
		wxMessageBox("Error interno: no hay una venta activa.");
		return;
	}

	long idProducto = 0;
	long cantidad = 0;
	
	if (!m_textIDQuitarProdVend->GetValue().ToLong(&idProducto) ||
		!m_textCantQuitarProdVend->GetValue().ToLong(&cantidad) ||
		idProducto <= 0 || cantidad <= 0) {
		wxMessageBox(wxString::FromUTF8("Ingrese un ID y una cantidad válidos mayores a 0."));
		return;
	}
	
	if (m_sistema->QuitarProductoDeVenta(*m_venta, static_cast<int>(idProducto), static_cast<int>(cantidad))) {
		wxMessageBox("Producto quitado de la venta.");
		m_textIDQuitarProdVend->Clear();
		m_textCantQuitarProdVend->Clear();
		CargarGrilla();
	} else {
		wxMessageBox(wxString::FromUTF8("No se pudo quitar: verifique que el producto esté en la venta y que la cantidad no supere la actual."));
	}
}

void HijaMVQuitarProd::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

