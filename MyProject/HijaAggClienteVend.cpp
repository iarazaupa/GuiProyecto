#include "HijaAggClienteVend.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaAggClienteVend::HijaAggClienteVend(Sistema *sistema) : BaseAggClienteVend(nullptr), m_sistema(sistema) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText4);
	EstilosUI::EstilizarEtiqueta(m_staticText5, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText6, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText7, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText8, false, true);
	EstilosUI::EstilizarCampo(m_textDNIAggClienteVend, "Ej: 40123456");
	EstilosUI::EstilizarCampo(m_textNomAggClienteVend, "Nombre y apellido");
	EstilosUI::EstilizarCampo(m_textEmailAggClienteVend, "correo@ejemplo.com");
	EstilosUI::EstilizarCampo(m_textTelAggClienteVend, "Ej: 342-5001234");
	EstilosUI::EstilizarBotonPrimario(m_BotonAgregarAggClienteVend, 150);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);
	Layout();
}

HijaAggClienteVend::~HijaAggClienteVend() {
	
}

void HijaAggClienteVend::ClickBtnAggClienteVend(wxCommandEvent& event)
{
	wxString dni = m_textDNIAggClienteVend->GetValue();
	wxString nombre = m_textNomAggClienteVend->GetValue();
	wxString email = m_textEmailAggClienteVend->GetValue();
	wxString telefono = m_textTelAggClienteVend->GetValue();
	
	if (dni.IsEmpty() || nombre.IsEmpty() || email.IsEmpty() || telefono.IsEmpty())
	{
		wxMessageBox("Complete todos los campos");
		return;
	}
	
	int id = wxAtoi(dni);
	
	bool agregado = m_sistema->agregarCliente(id,nombre.ToStdString(),email.ToStdString(),telefono.ToStdString());
	
	if (!agregado)
	{
		wxMessageBox("Ya existe un cliente con ese DNI");
		return;
	}
	
	wxMessageBox("Cliente agregado correctamente");
	
	m_textDNIAggClienteVend->Clear();
	m_textNomAggClienteVend->Clear();
	m_textEmailAggClienteVend->Clear();
	m_textTelAggClienteVend->Clear();
}

void HijaAggClienteVend::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

