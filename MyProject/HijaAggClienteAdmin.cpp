#include "HijaAggClienteAdmin.h"
#include "Sistema.h"
#include <wx/msgdlg.h>
#include "HijaMenuAdmin.h"
#include "EstilosUI.h"

HijaAggClienteAdmin::HijaAggClienteAdmin(wxWindow *parent, Sistema *sistema)
	: BaseAggClienteAdmin(parent), m_sistema(sistema), m_padre(parent) {
	
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText4);
	EstilosUI::EstilizarEtiqueta(m_staticText5, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText6, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText7, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText8, false, true);
	EstilosUI::EstilizarCampo(m_textDNIAggClienteVend, "Ej: 40123456");
	EstilosUI::EstilizarCampo(m_textNomAggClienteAdmin, "Nombre y apellido");
	EstilosUI::EstilizarCampo(m_textEmailAggClienteVend, "correo@ejemplo.com");
	EstilosUI::EstilizarCampo(m_textTelAggClienteAdmin, "Ej: 342-5001234");
	EstilosUI::EstilizarBotonPrimario(m_BotonAgregarAggClienteAdmin, 150);
	EstilosUI::EstilizarBotonSutil(m_buttonVolver, 110);

	Bind(wxEVT_CLOSE_WINDOW, &HijaAggClienteAdmin::AlCerrar, this);
	Layout();
}

HijaAggClienteAdmin::~HijaAggClienteAdmin() {
	
}

void HijaAggClienteAdmin::ClickBtnAggClienteAdmin(wxCommandEvent& event)
{
	wxString dni = m_textDNIAggClienteVend->GetValue();
	wxString nombre = m_textNomAggClienteAdmin->GetValue();
	wxString email = m_textEmailAggClienteVend->GetValue();
	wxString telefono = m_textTelAggClienteAdmin->GetValue();
	
	if (dni.IsEmpty() || nombre.IsEmpty() || email.IsEmpty() || telefono.IsEmpty())
	{
		wxMessageBox("Complete todos los campos");
		return;
	}
	
	int id = wxAtoi(dni);
	
	bool agregado = m_sistema->agregarCliente(id , nombre.ToStdString(),email.ToStdString(),telefono.ToStdString());
	
	if (!agregado)
	{
		wxMessageBox("Ya existe un cliente con ese DNI");
		return;
	}
	
	wxMessageBox("Cliente agregado correctamente");
	
	m_textDNIAggClienteVend->Clear();
	m_textNomAggClienteAdmin->Clear();
	m_textEmailAggClienteVend->Clear();
	m_textTelAggClienteAdmin->Clear();
}

void HijaAggClienteAdmin::AlCerrar(wxCloseEvent& event)
{
	m_padre->Enable();
	event.Skip();
}

void HijaAggClienteAdmin::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}
