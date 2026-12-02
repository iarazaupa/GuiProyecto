#include "HijaAdministradorContrasenia.h"
#include <wx/msgdlg.h>

HijaAdministradorContrasenia::HijaAdministradorContrasenia(Sistema *sistema)
	: BaseAdministradorContrasenia(nullptr), m_sistema(sistema)
{
	m_botonIngresarAdmin->SetDefault();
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
