#include "HijaListClienteAdmin.h"
#include "Sistema.h"
#include "EstilosUI.h"

HijaListClienteAdmin::HijaListClienteAdmin(wxWindow *parent, Sistema *sistema)
	: BaseListClienteAdmin(parent), m_sistema(sistema), m_padre(parent) {
	
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText91);
	EstilosUI::EstilizarTabla(m_GridListClienteAdmin, true);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	Bind(wxEVT_CLOSE_WINDOW, &HijaListClienteAdmin::AlCerrar, this);
	
	vector<Cliente> clientes;
	bool seLleno = m_sistema->ListarClientes(clientes);
	
	if (m_GridListClienteAdmin->GetNumberRows() > 0)
	{
		m_GridListClienteAdmin->DeleteRows(0, m_GridListClienteAdmin->GetNumberRows());
	}
	
	for (int i = 0; i < clientes.size(); i++)
	{
		Cliente c = clientes[i];
		
		m_GridListClienteAdmin->AppendRows(1);
		m_GridListClienteAdmin->SetCellValue(i, 0, wxString::Format("%d", c.GetID()));
		m_GridListClienteAdmin->SetCellValue(i, 1, wxString(c.getNombre()));
		m_GridListClienteAdmin->SetCellValue(i, 2, wxString(c.getTelefono()));
		m_GridListClienteAdmin->SetCellValue(i, 3, wxString(c.getEmail()));
		
	}
	EstilosUI::AjustarTabla(m_GridListClienteAdmin, {0});
	Layout();
}

HijaListClienteAdmin::~HijaListClienteAdmin() {
	
}

void HijaListClienteAdmin::AlCerrar(wxCloseEvent& event)
{
	m_padre->Enable();
	event.Skip();
}

void HijaListClienteAdmin::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

