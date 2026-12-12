#include "HijaAggClienteVend.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaAggClienteVend::HijaAggClienteVend(Sistema *sistema) : BaseAggClienteVend(nullptr), m_sistema(sistema) {
	EstilosUI::AplicarTemaVentana(this);
	//diseño a los espacios de ingresar texto
	EstilosUI::EstilizarTitulo(m_staticText4);
	EstilosUI::EstilizarEtiqueta(m_staticText5, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText6, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText7, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText8, false, true);
	//dando diseño a las etiquetas con valores de ejemplo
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
	//Carga las variables para poder definirlas con los valores ingresados en los cuadros de texto
	wxString dni = m_textDNIAggClienteVend->GetValue();
	wxString nombre = m_textNomAggClienteVend->GetValue();
	wxString email = m_textEmailAggClienteVend->GetValue();
	wxString telefono = m_textTelAggClienteVend->GetValue();
	//verifica que esten todos los datos cargados
	if (dni.IsEmpty() || nombre.IsEmpty() || email.IsEmpty() || telefono.IsEmpty())
	{
		wxMessageBox("Complete todos los campos");
		return;
	}
	
	// Verificación del email que tenga el arroba
	if (email.Find('@') == wxNOT_FOUND)
	{
		wxMessageBox("El email debe contener un @");
		m_textEmailAggClienteVend->SetFocus();
		return;
	}
	
	//Convierte el DNI de texto a número entero
	int id = wxAtoi(dni);
	
	//Dentro de la funcion de agregarCliente utiliza el metodo para buscar si ya existe un cliente agg con ese DNI. Si no existe, loa agrega
	bool agregado = m_sistema->agregarCliente(id,nombre.ToStdString(),email.ToStdString(),telefono.ToStdString());
	//Si existe, NO lo agrega
	if (!agregado)
	{
		wxMessageBox("Ya existe un cliente con ese DNI");
		return;
	}
	
	wxMessageBox("Cliente agregado correctamente");
	// limpia las celdas de los datos ya guardados
	m_textDNIAggClienteVend->Clear();
	m_textNomAggClienteVend->Clear();
	m_textEmailAggClienteVend->Clear();
	m_textTelAggClienteVend->Clear();
}
//cierra la ventana de AggCliente
void HijaAggClienteVend::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

