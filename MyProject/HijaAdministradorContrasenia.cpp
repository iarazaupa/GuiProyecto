#include "HijaAdministradorContrasenia.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaAdministradorContrasenia::HijaAdministradorContrasenia(Sistema *sistema)
	: BaseAdministradorContrasenia(nullptr), m_sistema(sistema)
{
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarSubtitulo(m_staticText74);
	EstilosUI::EstilizarCampo(m_textIngreseContraseniaAdmin, wxString::FromUTF8("Ingrese contraseña..."), 240);
	EstilosUI::EstilizarBotonPrimario(m_botonIngresarAdmin, 140);
	m_botonIngresarAdmin->SetDefault();
	m_textIngreseContraseniaAdmin->Bind(wxEVT_TEXT_ENTER, &HijaAdministradorContrasenia::ClickBotonIngresar, this);
	m_textIngreseContraseniaAdmin->SetFocus();
	Layout();
}

HijaAdministradorContrasenia::~HijaAdministradorContrasenia() {
	
}

void HijaAdministradorContrasenia::ClickBotonIngresar( wxCommandEvent& event )  {
	std::string password = m_textIngreseContraseniaAdmin->GetValue().ToStdString();
	
	if (m_sistema->verificarPassword(password))
	{
		wxMessageBox(wxString::FromUTF8("Contraseña correcta"));
		EndModal(wxID_OK);
	}
	else
	{
		wxMessageBox(wxString::FromUTF8("Contraseña incorrecta"));
	}
}
