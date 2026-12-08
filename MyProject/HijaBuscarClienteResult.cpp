#include "HijaBuscarClienteResult.h"
#include "EstilosUI.h"

HijaBuscarClienteResult::HijaBuscarClienteResult(wxWindow *parent) : BaseBuscarClienteResult(parent) {
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText88);
	EstilosUI::EstilizarEtiqueta(m_staticText89, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText90, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText91, true, false);
	EstilosUI::EstilizarEtiqueta(m_staticText92, true, false);
	EstilosUI::EstilizarEtiqueta(m_TextDniCliente, false, true);
	EstilosUI::EstilizarEtiqueta(m_textNombreCliente, false, true);
	EstilosUI::EstilizarEtiqueta(m_textEmailCliente);
	EstilosUI::EstilizarEtiqueta(m_textTelefonoCliente);
	Layout();
}

HijaBuscarClienteResult::~HijaBuscarClienteResult() {
	
}

