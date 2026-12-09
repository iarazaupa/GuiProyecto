#include "HijaAdministradorContrasenia.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaAdministradorContrasenia::HijaAdministradorContrasenia(Sistema *sistema)
	: BaseAdministradorContrasenia(nullptr), m_sistema(sistema)
{
	m_modo = m_sistema->existePasswordAdmin() ? MODO_LOGIN : MODO_CREAR_INICIAL;

	ConstruirControles();
	ConfigurarModo();

	m_botonIngresarAdmin->SetDefault();
	m_textIngreseContraseniaAdmin->Bind(wxEVT_TEXT_ENTER, &HijaAdministradorContrasenia::ClickBotonIngresar, this);
}

HijaAdministradorContrasenia::~HijaAdministradorContrasenia() {
	
}

void HijaAdministradorContrasenia::ConstruirControles() {
	// Desacoplar los controles heredados de los sizers base antes de reubicarlos
	if (m_staticText74->GetContainingSizer()) {
		m_staticText74->GetContainingSizer()->Detach(m_staticText74);
	}
	if (m_textIngreseContraseniaAdmin->GetContainingSizer()) {
		m_textIngreseContraseniaAdmin->GetContainingSizer()->Detach(m_textIngreseContraseniaAdmin);
	}
	if (m_botonIngresarAdmin->GetContainingSizer()) {
		m_botonIngresarAdmin->GetContainingSizer()->Detach(m_botonIngresarAdmin);
	}
	this->SetSizer(nullptr, true);

	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarSubtitulo(m_staticText74);
	EstilosUI::EstilizarBotonPrimario(m_botonIngresarAdmin, 140);

	m_sizerPrincipal = new wxBoxSizer(wxVERTICAL);
	m_sizerPrincipal->Add(m_staticText74, 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 16);

	// Campo de contraseña
	m_sizerPassword = new wxBoxSizer(wxVERTICAL);
	m_sizerPassword->Add(m_textIngreseContraseniaAdmin, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 16);
	m_sizerPrincipal->Add(m_sizerPassword, 0, wxEXPAND);

	// Sección de creación inicial: elegir 2 de 3 preguntas de seguridad
	m_sizerCrearPreguntas = new wxBoxSizer(wxVERTICAL);
	m_lblTituloPreguntas = new wxStaticText(this, wxID_ANY,
		wxString::FromUTF8("Preguntas de seguridad (elija 2 distintas):"));
	EstilosUI::EstilizarEtiqueta(m_lblTituloPreguntas, false, true);
	m_sizerCrearPreguntas->Add(m_lblTituloPreguntas, 0, wxLEFT | wxRIGHT | wxBOTTOM, 8);

	std::vector<std::string> preguntas = Sistema::ObtenerPreguntasSeguridad();
	wxArrayString opcionesPreguntas;
	for (size_t i = 0; i < preguntas.size(); i++) {
		opcionesPreguntas.Add(wxString::FromUTF8(preguntas[i].c_str()));
	}

	m_lblCrearPregunta1 = new wxStaticText(this, wxID_ANY, wxString::FromUTF8("Pregunta 1:"));
	EstilosUI::EstilizarEtiqueta(m_lblCrearPregunta1, true, false);
	m_cmbPregunta1 = new wxComboBox(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize,
		opcionesPreguntas, wxCB_READONLY);
	EstilosUI::EstilizarCombo(m_cmbPregunta1, 380);
	m_cmbPregunta1->SetSelection(0);

	m_textRespuesta1 = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0);
	EstilosUI::EstilizarCampo(m_textRespuesta1, wxString::FromUTF8("Respuesta 1..."), 380);

	m_lblCrearPregunta2 = new wxStaticText(this, wxID_ANY, wxString::FromUTF8("Pregunta 2:"));
	EstilosUI::EstilizarEtiqueta(m_lblCrearPregunta2, true, false);
	m_cmbPregunta2 = new wxComboBox(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize,
		opcionesPreguntas, wxCB_READONLY);
	EstilosUI::EstilizarCombo(m_cmbPregunta2, 380);
	m_cmbPregunta2->SetSelection(1);

	m_textRespuesta2 = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
	EstilosUI::EstilizarCampo(m_textRespuesta2, wxString::FromUTF8("Respuesta 2..."), 380);
	m_textRespuesta2->Bind(wxEVT_TEXT_ENTER, &HijaAdministradorContrasenia::ClickBotonIngresar, this);

	m_sizerCrearPreguntas->Add(m_lblCrearPregunta1, 0, wxLEFT | wxRIGHT | wxBOTTOM, 4);
	m_sizerCrearPreguntas->Add(m_cmbPregunta1, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
	m_sizerCrearPreguntas->Add(m_textRespuesta1, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);
	m_sizerCrearPreguntas->Add(m_lblCrearPregunta2, 0, wxLEFT | wxRIGHT | wxBOTTOM, 4);
	m_sizerCrearPreguntas->Add(m_cmbPregunta2, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
	m_sizerCrearPreguntas->Add(m_textRespuesta2, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 8);
	m_sizerPrincipal->Add(m_sizerCrearPreguntas, 0, wxEXPAND | wxLEFT | wxRIGHT, 12);

	// Seccion de recuperacion: responder las 2 preguntas elegidas
	m_sizerRecuperar = new wxBoxSizer(wxVERTICAL);
	m_lblRecPregunta1 = new wxStaticText(this, wxID_ANY, wxEmptyString);
	EstilosUI::EstilizarEtiqueta(m_lblRecPregunta1, false, true);
	m_textRecRespuesta1 = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0);
	EstilosUI::EstilizarCampo(m_textRecRespuesta1, wxString::FromUTF8("Respuesta 1..."), 380);

	m_lblRecPregunta2 = new wxStaticText(this, wxID_ANY, wxEmptyString);
	EstilosUI::EstilizarEtiqueta(m_lblRecPregunta2, false, true);
	m_textRecRespuesta2 = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
	EstilosUI::EstilizarCampo(m_textRecRespuesta2, wxString::FromUTF8("Respuesta 2..."), 380);
	m_textRecRespuesta2->Bind(wxEVT_TEXT_ENTER, &HijaAdministradorContrasenia::ClickBotonIngresar, this);

	m_sizerRecuperar->Add(m_lblRecPregunta1, 0, wxLEFT | wxRIGHT | wxBOTTOM, 4);
	m_sizerRecuperar->Add(m_textRecRespuesta1, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);
	m_sizerRecuperar->Add(m_lblRecPregunta2, 0, wxLEFT | wxRIGHT | wxBOTTOM, 4);
	m_sizerRecuperar->Add(m_textRecRespuesta2, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 8);
	m_sizerPrincipal->Add(m_sizerRecuperar, 0, wxEXPAND | wxLEFT | wxRIGHT, 12);

	// Botones principales
	m_botonVolver = new wxButton(this, wxID_ANY, wxString::FromUTF8("Volver"));
	EstilosUI::EstilizarBotonSecundario(m_botonVolver, 110);
	m_botonVolver->Bind(wxEVT_BUTTON, &HijaAdministradorContrasenia::ClickBotonVolver, this);

	m_sizerBotones = new wxBoxSizer(wxHORIZONTAL);
	m_sizerBotones->Add(m_botonVolver, 0, wxRIGHT, 10);
	m_sizerBotones->Add(m_botonIngresarAdmin, 0, 0, 0);
	m_sizerPrincipal->Add(m_sizerBotones, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxBOTTOM, 12);

	// Botón "Olvidé mi contraseña"
	m_botonOlvideContrasenia = new wxButton(this, wxID_ANY, wxString::FromUTF8("Olvid\303\251 mi contrase\303\261a"));
	EstilosUI::EstilizarBotonSutil(m_botonOlvideContrasenia, 180);
	m_botonOlvideContrasenia->Bind(wxEVT_BUTTON, &HijaAdministradorContrasenia::ClickBotonOlvideContrasenia, this);
	m_sizerPrincipal->Add(m_botonOlvideContrasenia, 0, wxALIGN_CENTER_HORIZONTAL | wxBOTTOM, 14);

	this->SetSizer(m_sizerPrincipal, true);
}

void HijaAdministradorContrasenia::ConfigurarModo() {
	bool verPassword = (m_modo == MODO_LOGIN || m_modo == MODO_CREAR_INICIAL || m_modo == MODO_NUEVA_PASSWORD);
	bool verCrearPreguntas = (m_modo == MODO_CREAR_INICIAL);
	bool verRecuperar = (m_modo == MODO_RECUPERAR);
	bool verOlvide = (m_modo == MODO_LOGIN);
	bool verVolver = (m_modo == MODO_RECUPERAR || m_modo == MODO_NUEVA_PASSWORD);

	m_sizerPrincipal->Show(m_sizerPassword, verPassword, true);
	m_sizerPrincipal->Show(m_sizerCrearPreguntas, verCrearPreguntas, true);
	m_sizerPrincipal->Show(m_sizerRecuperar, verRecuperar, true);
	m_sizerBotones->Show(m_botonVolver, verVolver);
	m_sizerPrincipal->Show(m_botonOlvideContrasenia, verOlvide);

	m_textIngreseContraseniaAdmin->Clear();

	switch (m_modo) {
		case MODO_LOGIN:
			SetTitle(wxString::FromUTF8("Acceso Administrador"));
			m_staticText74->SetLabel(wxString::FromUTF8("Ingrese contrase\303\261a:"));
			EstilosUI::EstilizarCampo(m_textIngreseContraseniaAdmin, wxString::FromUTF8("Ingrese contrase\303\261a..."), 300);
			m_botonIngresarAdmin->SetLabel(wxString::FromUTF8("Ingresar"));
			m_textIngreseContraseniaAdmin->SetFocus();
			break;

		case MODO_CREAR_INICIAL:
			SetTitle(wxString::FromUTF8("Configuraci\303\263n Inicial de Administrador"));
			m_staticText74->SetLabel(wxString::FromUTF8("Cree su contrase\303\261a de administrador:"));
			EstilosUI::EstilizarCampo(m_textIngreseContraseniaAdmin, wxString::FromUTF8("Nueva contrase\303\261a (m\303\241x. 19)..."), 380);
			m_cmbPregunta1->SetSelection(0);
			m_cmbPregunta2->SetSelection(1);
			m_textRespuesta1->Clear();
			m_textRespuesta2->Clear();
			m_botonIngresarAdmin->SetLabel(wxString::FromUTF8("Guardar"));
			m_textIngreseContraseniaAdmin->SetFocus();
			break;

		case MODO_RECUPERAR:
			SetTitle(wxString::FromUTF8("Recuperar Contrase\303\261a"));
			m_staticText74->SetLabel(wxString::FromUTF8("Responda sus preguntas de seguridad:"));
			m_textRecRespuesta1->Clear();
			m_textRecRespuesta2->Clear();
			m_botonIngresarAdmin->SetLabel(wxString::FromUTF8("Verificar"));
			m_botonVolver->SetLabel(wxString::FromUTF8("Volver"));
			m_textRecRespuesta1->SetFocus();
			break;

		case MODO_NUEVA_PASSWORD:
			SetTitle(wxString::FromUTF8("Nueva Contrase\303\261a"));
			m_staticText74->SetLabel(wxString::FromUTF8("Ingrese su nueva contrase\303\261a:"));
			EstilosUI::EstilizarCampo(m_textIngreseContraseniaAdmin, wxString::FromUTF8("Nueva contrase\303\261a (m\303\241x. 19)..."), 300);
			m_botonIngresarAdmin->SetLabel(wxString::FromUTF8("Guardar"));
			m_botonVolver->SetLabel(wxString::FromUTF8("Cancelar"));
			m_textIngreseContraseniaAdmin->SetFocus();
			break;
	}

	SetSizeHints(wxSize(360, 180), wxDefaultSize);
	m_sizerPrincipal->Layout();
	Fit();
	Centre(wxBOTH);
}

void HijaAdministradorContrasenia::ClickBotonOlvideContrasenia(wxCommandEvent& event) {
	int p1 = -1;
	int p2 = -1;
	if (!m_sistema->obtenerPreguntasConfiguradas(p1, p2)) {
		wxMessageBox(wxString::FromUTF8("No se encontraron preguntas de seguridad configuradas."),
		             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		return;
	}

	std::vector<std::string> preguntas = Sistema::ObtenerPreguntasSeguridad();
	if (p1 < 0 || p1 >= static_cast<int>(preguntas.size()) ||
	    p2 < 0 || p2 >= static_cast<int>(preguntas.size())) {
		wxMessageBox(wxString::FromUTF8("Las preguntas de seguridad guardadas no son v\303\241lidas."),
		             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		return;
	}

	m_lblRecPregunta1->SetLabel(wxString::FromUTF8(preguntas[p1].c_str()));
	m_lblRecPregunta2->SetLabel(wxString::FromUTF8(preguntas[p2].c_str()));
	m_modo = MODO_RECUPERAR;
	ConfigurarModo();
}

void HijaAdministradorContrasenia::ClickBotonVolver(wxCommandEvent& event) {
	m_modo = MODO_LOGIN;
	ConfigurarModo();
}

bool HijaAdministradorContrasenia::ValidarPasswordCampo(const std::string& password) {
	if (password.empty()) {
		wxMessageBox(wxString::FromUTF8("La contrase\303\261a no puede estar vac\303\255a."),
		             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
		m_textIngreseContraseniaAdmin->SetFocus();
		return false;
	}
	if (password.size() >= 20) {
		wxMessageBox(wxString::FromUTF8("La contrase\303\261a debe tener como m\303\241ximo 19 caracteres."),
		             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
		m_textIngreseContraseniaAdmin->SetFocus();
		return false;
	}
	return true;
}

void HijaAdministradorContrasenia::ClickBotonIngresar( wxCommandEvent& event ) {
	if (m_modo == MODO_CREAR_INICIAL) {
		std::string password = m_textIngreseContraseniaAdmin->GetValue().ToStdString();
		if (!ValidarPasswordCampo(password)) {
			return;
		}

		int p1 = m_cmbPregunta1->GetSelection();
		int p2 = m_cmbPregunta2->GetSelection();
		if (p1 == wxNOT_FOUND || p2 == wxNOT_FOUND || p1 == p2) {
			wxMessageBox(wxString::FromUTF8("Debe elegir 2 preguntas de seguridad distintas."),
			             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
			return;
		}

		std::string r1 = m_textRespuesta1->GetValue().ToStdString();
		std::string r2 = m_textRespuesta2->GetValue().ToStdString();
		if (r1.empty() || r2.empty()) {
			wxMessageBox(wxString::FromUTF8("Debe responder ambas preguntas de seguridad."),
			             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
			return;
		}
		if (r1.size() >= 50 || r2.size() >= 50) {
			wxMessageBox(wxString::FromUTF8("Cada respuesta debe tener menos de 50 caracteres."),
			             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
			return;
		}

		if (m_sistema->crearPasswordAdmin(password, p1, r1, p2, r2)) {
			wxMessageBox(wxString::FromUTF8("Contrase\303\261a y preguntas guardadas correctamente. Ahora ingrese para continuar."),
			             wxString::FromUTF8("Informaci\303\263n"), wxOK | wxICON_INFORMATION, this);
			m_modo = MODO_LOGIN;
			ConfigurarModo();
		} else {
			wxMessageBox(wxString::FromUTF8("Verifique que las respuestas no est\303\251n vac\303\255as y que se pueda escribir config.dat."),
			             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		}
		return;
	}

	if (m_modo == MODO_RECUPERAR) {
		std::string r1 = m_textRecRespuesta1->GetValue().ToStdString();
		std::string r2 = m_textRecRespuesta2->GetValue().ToStdString();
		if (r1.empty() || r2.empty()) {
			wxMessageBox(wxString::FromUTF8("Debe responder ambas preguntas de seguridad."),
			             wxString::FromUTF8("Aviso"), wxOK | wxICON_WARNING, this);
			return;
		}

		if (m_sistema->verificarRespuestasSeguridad(r1, r2)) {
			wxMessageBox(wxString::FromUTF8("Respuestas correctas. Ahora cree una nueva contrase\303\261a."),
			             wxString::FromUTF8("Informaci\303\263n"), wxOK | wxICON_INFORMATION, this);
			m_modo = MODO_NUEVA_PASSWORD;
			ConfigurarModo();
		} else {
			wxMessageBox(wxString::FromUTF8("Una o ambas respuestas son incorrectas."),
			             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
			m_textRecRespuesta1->Clear();
			m_textRecRespuesta2->Clear();
			m_textRecRespuesta1->SetFocus();
		}
		return;
	}

	if (m_modo == MODO_NUEVA_PASSWORD) {
		std::string nuevaPassword = m_textIngreseContraseniaAdmin->GetValue().ToStdString();
		if (!ValidarPasswordCampo(nuevaPassword)) {
			return;
		}

		if (m_sistema->actualizarPasswordAdmin(nuevaPassword)) {
			wxMessageBox(wxString::FromUTF8("Contrase\303\261a actualizada correctamente. Ahora ingrese para continuar."),
			             wxString::FromUTF8("Informaci\303\263n"), wxOK | wxICON_INFORMATION, this);
			m_modo = MODO_LOGIN;
			ConfigurarModo();
		} else {
			wxMessageBox(wxString::FromUTF8("No se pudo actualizar config.dat."),
			             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		}
		return;
	}

	std::string password = m_textIngreseContraseniaAdmin->GetValue().ToStdString();
	if (m_sistema->verificarPassword(password)) {
		wxMessageBox(wxString::FromUTF8("Contrase\303\261a correcta"),
		             wxString::FromUTF8("Informaci\303\263n"), wxOK | wxICON_INFORMATION, this);
		EndModal(wxID_OK);
	} else {
		wxMessageBox(wxString::FromUTF8("Contrase\303\261a incorrecta"),
		             wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		m_textIngreseContraseniaAdmin->Clear();
		m_textIngreseContraseniaAdmin->SetFocus();
	}
}
