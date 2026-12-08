#include "HijaPrincipal.h"
#include "HijaMenuPrincipalVend.h"
#include "HijaAdministradorContrasenia.h"
#include "HijaMenuAdmin.h"
#include "Sistema.h"
#include "EstilosUI.h"

HijaPrincipal::HijaPrincipal(Sistema *sistema) : BasePrincipal(nullptr), m_sistema(sistema){
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText2);
	EstilosUI::EstilizarBotonPrimario(m_venta, 150);
	EstilosUI::EstilizarBotonSecundario(m_admin, 150);
	Layout();
}

HijaPrincipal::~HijaPrincipal() {
	
}

void HijaPrincipal::ClickBotonVendedor( wxCommandEvent& event )  {
	HijaMenuPrincipalVend *win = new HijaMenuPrincipalVend(m_sistema);
	win->Show();
	
	this->Close();
}

void HijaPrincipal::ClickBotonAdministrador( wxCommandEvent& event )  {
	HijaAdministradorContrasenia dlg(m_sistema);
	this->Hide();
	
	if (dlg.ShowModal() == wxID_OK) {
		HijaMenuAdmin *win = new HijaMenuAdmin(m_sistema);
		win->Show();
		this->Close();
	} else {
		this->Show();
	}
}

