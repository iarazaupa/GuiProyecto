#include "HijaModificarCliente.h"
#include "EstilosUI.h"
#include <wx/string.h>
#include <wx/msgdlg.h>

HijaModificarCliente::HijaModificarCliente(HijaMenuPrincipalVend *menuVend, Sistema *sistema, long dni) : BaseModificarCliente(nullptr), m_menuVend(menuVend), m_sistema(sistema) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText88);
	EstilosUI::EstilizarEtiqueta(m_staticText89, true, false);
	EstilosUI::EstilizarEtiqueta(m_TextDniCliente, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText126, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText1261, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText1262, false, true);
	EstilosUI::EstilizarCampo(m_TextModifNombreCliente);
	EstilosUI::EstilizarCampo(m_TextModifEmailCliente);
	EstilosUI::EstilizarCampo(m_TextModifTelefonoCliente);
	EstilosUI::EstilizarBotonPrimario(m_BotonGuardarModificacion, 150);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	Cliente c = m_sistema->BuscarCliente(dni);
	
	m_TextDniCliente->SetLabel(wxString::Format("%ld", c.GetID()));
	m_TextModifNombreCliente->SetValue(c.getNombre());
	m_TextModifEmailCliente->SetValue(c.getEmail());
	m_TextModifTelefonoCliente->SetValue(c.getTelefono());
	Layout();
}

HijaModificarCliente::~HijaModificarCliente() {
	
}

void HijaModificarCliente::ClickBotonModificarCliente( wxCommandEvent& event )  {
	int dni = wxAtoi(m_TextDniCliente->GetLabel());
	wxString nombre = m_TextModifNombreCliente->GetValue();
	wxString email = m_TextModifEmailCliente->GetValue();
	wxString telefono = m_TextModifTelefonoCliente->GetValue();
	
	if (nombre.IsEmpty() || email.IsEmpty() || telefono.IsEmpty()) {
		wxMessageBox("Complete todos los campos");
		return;
	}
	
	bool modificado = m_sistema->ModificarCliente(dni,nombre.ToStdString(),email.ToStdString(),telefono.ToStdString());
	
	if (!modificado) {
		wxMessageBox("El Cliente no se pudo modificar");
		return;
	}
	
	wxMessageBox("Cliente modificado correctamente");
	m_menuVend->CargarClientes();
	
	Close();
}

void HijaModificarCliente::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

