#include "HijaVentaConfirmadaVend.h"
#include "wxfb_project.h"
#include "Venta.h"
#include "EstilosUI.h"


HijaVentaConfirmadaVend::HijaVentaConfirmadaVend(wxWindow *parent, Venta *venta) : BaseVentaConfirmadaVend(parent) {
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
	EstilosUI::EstilizarEtiqueta(m_textVentaConfID, false, true);
	EstilosUI::EstilizarEtiqueta(m_textClienteConf, false, true);
	EstilosUI::EstilizarEtiqueta(m_textProductoConf);
	EstilosUI::EstilizarEtiqueta(m_textCantidadConf);
	EstilosUI::EstilizarEtiqueta(m_textPrecioUnitarioConf);
	EstilosUI::EstilizarEtiqueta(m_textSubtotalConf);
	EstilosUI::EstilizarEtiqueta(m_textFechaConf);
	EstilosUI::EstilizarSubtitulo(m_textTotalConf);
	EstilosUI::EstilizarBotonPrimario(m_MenuPrincipalVConf, 160);

	m_MenuPrincipalVConf->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
		EndModal(wxID_OK);
	});
	
	if (venta == nullptr) return;
	
	m_textVentaConfID->SetLabel(wxString::Format("%d", venta->GetID()));
	
	if (venta->GetCliente() != nullptr) {
		m_textClienteConf->SetLabel(wxString::FromUTF8(venta->GetCliente()->getNombre().c_str()));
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
	
	m_textProductoConf->SetLabel(productos);
	m_textCantidadConf->SetLabel(cantidades);
	m_textPrecioUnitarioConf->SetLabel(precios);
	m_textSubtotalConf->SetLabel(subtotales);
	m_textFechaConf->SetLabel(venta->Getfecha());
	m_textTotalConf->SetLabel(wxString::Format("$%.2f", venta->Gettotal()));
	
	Layout();
	GetSizer()->Fit(this);
	Centre();
}

HijaVentaConfirmadaVend::~HijaVentaConfirmadaVend() {
	
}

