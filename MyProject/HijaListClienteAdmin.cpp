#include "HijaListClienteAdmin.h"
#include "Sistema.h"

HijaListClienteAdmin::HijaListClienteAdmin(wxWindow *parent, Sistema *sistema)
	: BaseListClienteAdmin(parent), m_sistema(sistema), m_padre(parent) {
	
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
	}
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

