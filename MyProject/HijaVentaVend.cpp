#include "HijaVentaVend.h"
#include "Sistema.h"
#include <wx/msgdlg.h>
#include "HijaMenuVentaVend.h"
#include "wxfb_project.h"
#include "EstilosUI.h"

HijaVentaVend::HijaVentaVend(Sistema *sistema) : BaseVentaVend(nullptr),  m_sistema(sistema) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText9);
	EstilosUI::EstilizarEtiqueta(m_staticText10, false, true);
	EstilosUI::EstilizarCampo(m_TextoVentaVend, "Ingrese DNI del cliente...", 180);
	EstilosUI::EstilizarBotonPrimario(m_BotonBuscarVentaVend, 150);
	m_BotonBuscarVentaVend->SetDefault();
	Layout();
}

HijaVentaVend::~HijaVentaVend() {
	
}


void HijaVentaVend::ClickBotonBuscar(wxCommandEvent& event)
{
	int idCliente = wxAtoi(m_TextoVentaVend->GetValue());
	
	if (idCliente <= 0)
	{
		wxMessageBox("Ingrese un ID válido.");
		return;
	}
	
	m_idCliente = idCliente;
	
	if (m_sistema->verificarDniVenta(idCliente))
	{
		HijaMenuVentaVend* ventana = new HijaMenuVentaVend(m_sistema, m_idCliente);
		
		// Cuando se cierre el menú de venta, cerrar esta ventana también
		ventana->Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& e) {
			this->Close();
			e.Skip();
		});
		
		ventana->Show();
		
		// Ocultar esta ventana sin cerrarla
		this->Hide();
	}
	else
	{
		wxMessageBox("No existe un cliente con ese ID.");
	}
}

