#include "HijaTicketActualVend.h"
#include "EstilosUI.h"

HijaTicketActualVend::HijaTicketActualVend(wxWindow *parent, Venta* venta) : BaseTicketActual(parent) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText20);
	EstilosUI::EstilizarEtiqueta(m_staticText21, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText23, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText25, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText27, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText29, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText31, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText33, true, false);
	EstilosUI::EstilizarSubtitulo(m_staticText35);
	EstilosUI::EstilizarEtiqueta(m_textVentaID, false, true);
	EstilosUI::EstilizarEtiqueta(m_textCliente, false, true);
	EstilosUI::EstilizarEtiqueta(m_textProducto);
	EstilosUI::EstilizarEtiqueta(m_textCantidad);
	EstilosUI::EstilizarEtiqueta(m_textPrecioUnitario);
	EstilosUI::EstilizarEtiqueta(m_textSubtotal);
	EstilosUI::EstilizarEtiqueta(m_textFecha);
	EstilosUI::EstilizarSubtitulo(m_textTotal);

	if (venta == nullptr) return;
	
	venta->CalcularTotal();
	m_textVentaID->SetLabel(wxString::Format("%d", venta->GetID()));
	
	if (venta->GetCliente() != nullptr) {
		m_textCliente->SetLabel(wxString::FromUTF8(venta->GetCliente()->getNombre().c_str()));
	}
	
	wxString productos, cantidades, precios, subtotales;
	vector<DetalleVenta> detalles = venta->GetDetalles();
	
	for (size_t i = 0; i < detalles.size(); i++) {
		Producto* p = detalles[i].GetProducto();
		if (p == nullptr) continue;
		
		if (!productos.IsEmpty()) {
			productos += "\n";
			cantidades += "\n";
			precios += "\n";
			subtotales += "\n";
		}
		
		productos  += wxString(p->GetNombre());
		cantidades += wxString::Format("%d", detalles[i].GetCantidad());
		precios    += wxString::Format("$%.2f", p->GetPrecio());
		subtotales += wxString::Format("$%.2f", detalles[i].CalcularSubtotal());
	}
	
	m_textProducto->SetLabel(productos.IsEmpty() ? "-" : productos);
	m_textCantidad->SetLabel(cantidades.IsEmpty() ? "0" : cantidades);
	m_textPrecioUnitario->SetLabel(precios.IsEmpty() ? "$0.00" : precios);
	m_textSubtotal->SetLabel(subtotales.IsEmpty() ? "$0.00" : subtotales);
	m_textFecha->SetLabel(venta->ObtenerFechaActual());
	m_textTotal->SetLabel(wxString::Format("$%.2f", venta->Gettotal()));
	
	Layout();
	GetSizer()->Fit(this);
	Centre();
}

HijaTicketActualVend::~HijaTicketActualVend() {
	
}

