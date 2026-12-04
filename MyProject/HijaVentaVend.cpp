#include "HijaVentaVend.h"
#include "Sistema.h"
#include <wx/msgdlg.h>
#include "HijaMenuVentaVend.h"
#include "wxfb_project.h"

HijaVentaVend::HijaVentaVend(Sistema *sistema) : BaseVentaVend(nullptr),  m_sistema(sistema) {
	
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

