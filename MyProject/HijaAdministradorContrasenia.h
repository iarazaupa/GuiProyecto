#ifndef HIJAADMINISTRADORCONTRASENIA_H
#define HIJAADMINISTRADORCONTRASENIA_H
#include "wxfb_project.h"
#include "Sistema.h"
#include <wx/combobox.h>

class HijaAdministradorContrasenia : public BaseAdministradorContrasenia {
	
private:
	enum ModoVentana {
		MODO_LOGIN,
		MODO_CREAR_INICIAL,
		MODO_RECUPERAR,
		MODO_NUEVA_PASSWORD
	};

	Sistema *m_sistema;
	ModoVentana m_modo;

	wxBoxSizer* m_sizerPrincipal;
	wxBoxSizer* m_sizerPassword;
	wxBoxSizer* m_sizerCrearPreguntas;
	wxBoxSizer* m_sizerRecuperar;
	wxBoxSizer* m_sizerBotones;

	wxStaticText* m_lblTituloPreguntas;
	wxStaticText* m_lblCrearPregunta1;
	wxComboBox* m_cmbPregunta1;
	wxTextCtrl* m_textRespuesta1;
	wxStaticText* m_lblCrearPregunta2;
	wxComboBox* m_cmbPregunta2;
	wxTextCtrl* m_textRespuesta2;

	wxStaticText* m_lblRecPregunta1;
	wxTextCtrl* m_textRecRespuesta1;
	wxStaticText* m_lblRecPregunta2;
	wxTextCtrl* m_textRecRespuesta2;

	wxButton* m_botonOlvideContrasenia;
	wxButton* m_botonVolver;

	void ConstruirControles();
	void ConfigurarModo();
	bool ValidarPasswordCampo(const std::string& password);
	void ClickBotonOlvideContrasenia(wxCommandEvent& event);
	void ClickBotonVolver(wxCommandEvent& event);

protected:
	void ClickBotonIngresar( wxCommandEvent& event )  override;
	
public:
	HijaAdministradorContrasenia(Sistema *Sistema);
	~HijaAdministradorContrasenia();
};

#endif
