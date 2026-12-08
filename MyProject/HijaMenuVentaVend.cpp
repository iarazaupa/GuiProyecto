#include "HijaMenuVentaVend.h"
#include "HijaMVAggProductoVend.h"
#include "Venta.h"
#include "HijaTicketActualVend.h"
#include "HijaMVQuitarProd.h"
#include <wx/msgdlg.h>
#include "HijaVentaConfirmadaVend.h"
#include "EstilosUI.h"

HijaMenuVentaVend::HijaMenuVentaVend(Sistema *sistema, int idCliente): BaseMenuVentaVend(nullptr), m_sistema(sistema), m_idCliente(idCliente){
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText11);
	EstilosUI::EstilizarEtiqueta(m_staticText92, true, false);
	EstilosUI::EstilizarEtiqueta(m_nombreCliente, false, true);
	EstilosUI::EstilizarSubtitulo(m_staticTextResumen);
	EstilosUI::EstilizarSubtitulo(m_textTotalResumen);
	EstilosUI::EstilizarTabla(m_GridTicketResumen, true);
	EstilosUI::EstilizarBotonPrimario(m_BotonAggProductoMenuVentaVend, 180);
	EstilosUI::EstilizarBotonPeligro(m_BotonQuitProductoMenuVentaVend, 180, false);
	EstilosUI::EstilizarBotonSecundario(m_BotonTicketMenuVentaVend, 180);
	EstilosUI::EstilizarBotonExito(m_BotonConfVentaMenuVentaVend, 180);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	m_sistema->ActualizarProductos();
	m_cliente = m_sistema->BuscarCliente(idCliente);
	int idVenta = static_cast<int>(m_sistema->VerVentas().size()) + 1;
	m_nombreCliente->SetLabel(m_cliente.getNombre());
	m_venta = new Venta(idVenta, &m_cliente);
	
	m_BotonConfVentaMenuVentaVend->Bind(wxEVT_BUTTON, &HijaMenuVentaVend::ClickBotonConfirmarVenta, this);
	ActualizarResumenTicket();
	Layout();
}

void HijaMenuVentaVend::ActualizarResumenTicket() {
	if (!m_GridTicketResumen || m_venta == nullptr) return;
	if (m_GridTicketResumen->GetNumberRows() > 0) {
		m_GridTicketResumen->DeleteRows(0, m_GridTicketResumen->GetNumberRows());
	}

	m_venta->CalcularTotal();
	vector<DetalleVenta> detalles = m_venta->GetDetalles();
	for (size_t i = 0; i < detalles.size(); ++i) {
		Producto* p = detalles[i].GetProducto();
		if (p == nullptr) continue;
		int fila = m_GridTicketResumen->GetNumberRows();
		m_GridTicketResumen->AppendRows(1);
		m_GridTicketResumen->SetCellValue(fila, 0, wxString(p->GetNombre()));
		m_GridTicketResumen->SetCellValue(fila, 1, wxString::Format("%d", detalles[i].GetCantidad()));
		m_GridTicketResumen->SetCellValue(fila, 2, wxString::Format("$%.2f", detalles[i].CalcularSubtotal()));
	}

	EstilosUI::AjustarTabla(m_GridTicketResumen, {1, 2});
	m_textTotalResumen->SetLabel(wxString::Format("Total: $%.2f", m_venta->Gettotal()));
	Layout();
}

HijaMenuVentaVend::~HijaMenuVentaVend() {
	delete m_venta;
}

void HijaMenuVentaVend::ClickBotonAggProducto( wxCommandEvent& event )  {
	this->Disable();
	HijaMVAggProductoVend* ventana = new HijaMVAggProductoVend(this, m_sistema, m_venta);
	ventana->Show();
	ventana->Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& e) {
		this->Enable();
		this->ActualizarResumenTicket();
		e.Skip();
	});
}

void HijaMenuVentaVend::ClickBotonQuitProductoMenuVentaVendOnButtonClick( wxCommandEvent& event )  {
	this->Disable();
	HijaMVQuitarProd *win = new HijaMVQuitarProd(this, m_sistema, m_venta);
	win->Show();
	win->Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& e) {
		this->Enable();
		this->ActualizarResumenTicket();
		e.Skip();
	});
}

void HijaMenuVentaVend::ClickBotonTicket( wxCommandEvent& event ) {
	HijaTicketActualVend ventana(this, m_venta);
	ventana.ShowModal();
}

void HijaMenuVentaVend::ClickBotonConfirmarVenta( wxCommandEvent& event ) {
	if (m_venta->GetDetalles().empty()) {
		wxMessageBox("Agregue al menos un producto antes de confirmar la venta.");
		return;
	}
	
	m_sistema->ConfirmarVenta(*m_venta);
	m_sistema->ActualizarProductos();
	
	HijaVentaConfirmadaVend ventana(this, m_venta);
	ventana.ShowModal();
	
	Close();
}

void HijaMenuVentaVend::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

