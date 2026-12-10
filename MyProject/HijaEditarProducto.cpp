#include "HijaEditarProducto.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

void HijaEditarProducto::CargarTabla()
{
	vector<Producto> productos;
	
	if (!m_sistema->ListarProductos(productos))
		return;
	
	// Borro las filas existentes
	if (m_TablaAggProductoAdmin->GetNumberRows() > 0)
		m_TablaAggProductoAdmin->DeleteRows(0, m_TablaAggProductoAdmin->GetNumberRows());
	
	// Agrego las filas necesarias
	m_TablaAggProductoAdmin->AppendRows(productos.size());
	
	cout << "Filas: " << m_TablaAggProductoAdmin->GetNumberRows() << endl;
	cout << "Columnas: " << m_TablaAggProductoAdmin->GetNumberCols() << endl;
	cout << "Productos: " << productos.size() << endl;
	
	// Cargo los datos
	for (size_t i = 0; i < productos.size(); i++)
	{
		cout << "Fila: " << i << endl;
		m_TablaAggProductoAdmin->SetCellValue(i, 0, wxString::Format("%d", productos[i].GetID()));
		m_TablaAggProductoAdmin->SetCellValue(i, 1, wxString(productos[i].GetNombre()));
		
		if (m_TablaAggProductoAdmin->GetNumberCols() > 2)
			m_TablaAggProductoAdmin->SetCellValue(i, 2, wxString(productos[i].GetCategoria()));
		
		if (m_TablaAggProductoAdmin->GetNumberCols() > 3)
			m_TablaAggProductoAdmin->SetCellValue(i, 3, wxString::Format("%.2f", productos[i].GetPrecio()));
		
		if (m_TablaAggProductoAdmin->GetNumberCols() > 4)
			m_TablaAggProductoAdmin->SetCellValue(i, 4, wxString::Format("%d", productos[i].GetStock()));
	}
	EstilosUI::AjustarTabla(m_TablaAggProductoAdmin, {0, 3, 4}, 4, 5);
}


void HijaEditarProducto::CargarCategorias()
{
	wxString valorActual = m_BoxCategoriaAdmin->GetValue();
	m_BoxCategoriaAdmin->Clear();
	
	vector<string> categorias = m_sistema->ObtenerCategorias();
	
	for (const string& categoria : categorias)
	{
		m_BoxCategoriaAdmin->Append(categoria);
	}
	
	if (!valorActual.IsEmpty())
	{
		int indice = m_BoxCategoriaAdmin->FindString(valorActual);
		if (indice != wxNOT_FOUND)
			m_BoxCategoriaAdmin->SetSelection(indice);
		else
			m_BoxCategoriaAdmin->SetValue(valorActual);
	}
}

HijaEditarProducto::HijaEditarProducto(wxWindow *parent,Sistema *sistema): BaseEditarProducto(parent), m_sistema(sistema), m_padre(parent)
{
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText92);
	EstilosUI::EstilizarTabla(m_TablaAggProductoAdmin, true);
	EstilosUI::EstilizarEtiqueta(m_staticText93, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText97, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText98, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText99, false, true);
	EstilosUI::EstilizarCampo(m_TextNomAdmin, "Nombre", 140);
	EstilosUI::EstilizarCombo(m_BoxCategoriaAdmin, 140);
	EstilosUI::EstilizarCampo(m_TextPrecioAdmin, "0.00", 110);
	EstilosUI::EstilizarCampo(m_TextStockAdmin, "0", 90);
	EstilosUI::EstilizarBotonPrimario(m_BotonGuardarAdmin, 150);
	EstilosUI::EstilizarBotonSutil(m_BotonVolver, 110);

	Bind(wxEVT_CLOSE_WINDOW, &HijaEditarProducto::AlCerrar, this);
	m_BoxCategoriaAdmin->SetValue("");
	CargarCategorias();
	CargarTabla();
	m_idObservadorCategorias = m_sistema->SuscribirCambioCategorias([this]() {
		CargarCategorias();
		CargarTabla();
	});
	Layout();
}

void HijaEditarProducto::AlCerrar(wxCloseEvent& event)
{
	m_padre->Enable();
	event.Skip();
}

HijaEditarProducto::~HijaEditarProducto() {
	if (m_sistema != nullptr && m_idObservadorCategorias != -1) {
		m_sistema->DesuscribirCambioCategorias(m_idObservadorCategorias);
		m_idObservadorCategorias = -1;
	}
}

void HijaEditarProducto::ClickEnFila(wxGridEvent& event)
{
	int fila = event.GetRow();
	
	if (fila < 0 || fila >= m_TablaAggProductoAdmin->GetNumberRows())
		return;
	
	m_idProductoSeleccionado = wxAtoi(
									  m_TablaAggProductoAdmin->GetCellValue(fila, 0));
	
	m_TextNomAdmin->SetValue(
							 m_TablaAggProductoAdmin->GetCellValue(fila, 1));
	
	// Categoría (solo si existe la columna)
	// Categoría
	if (m_TablaAggProductoAdmin->GetNumberCols() > 2)
	{
		wxString categoria = m_TablaAggProductoAdmin->GetCellValue(fila, 2);
		
		cout << "Categoria seleccionada: " 
			<< categoria.ToStdString() 
			<< endl;
		
		int indice = m_BoxCategoriaAdmin->FindString(categoria);
		
		if (indice != wxNOT_FOUND)
		{
			// Si la categoría ya existe, la selecciona
			m_BoxCategoriaAdmin->SetSelection(indice);
		}
		else
		{
			// Si no existe, la agrega y la selecciona
			m_BoxCategoriaAdmin->Append(categoria);
			m_BoxCategoriaAdmin->SetSelection(m_BoxCategoriaAdmin->GetCount() - 1);
		}	
	}
	else
	{
		m_BoxCategoriaAdmin->SetSelection(wxNOT_FOUND);
	}
	
	// Precio
	if (m_TablaAggProductoAdmin->GetNumberCols() > 3)
		m_TextPrecioAdmin->SetValue(
									m_TablaAggProductoAdmin->GetCellValue(fila, 3));
	else
		m_TextPrecioAdmin->Clear();
	
	// Stock
	if (m_TablaAggProductoAdmin->GetNumberCols() > 4)
		m_TextStockAdmin->SetValue(
								   m_TablaAggProductoAdmin->GetCellValue(fila, 4));
	else
		m_TextStockAdmin->Clear();
	
	event.Skip();
}


void HijaEditarProducto::ClickBotonGuardar(wxCommandEvent& event)
{
	string nombre = m_TextNomAdmin->GetValue().ToStdString();
	wxString categoriaWx = m_BoxCategoriaAdmin->GetValue();
	categoriaWx.Trim(true).Trim(false);
	string categoria = categoriaWx.ToStdString();
	double precio = wxAtof(m_TextPrecioAdmin->GetValue());
	int stock = wxAtoi(m_TextStockAdmin->GetValue());
	
	if (categoria.empty()) {
		wxMessageBox("Seleccione o ingrese una categoria valida.");
		return;
	}
	
	Producto producto(
					  m_idProductoSeleccionado,
					  nombre,
					  categoria,
					  precio,
					  stock
					  );
	
	if (m_sistema->EditarProducto(producto))
	{
		wxMessageBox("Producto editado correctamente.");
		
		m_TextNomAdmin->Clear();
		m_TextPrecioAdmin->Clear();
		m_TextStockAdmin->Clear();
		m_BoxCategoriaAdmin->SetSelection(wxNOT_FOUND);
		m_BoxCategoriaAdmin->SetValue("");
		
		m_idProductoSeleccionado = -1;
	}
	else
	{
		wxMessageBox("No se pudo editar el producto.");
	}
}

void HijaEditarProducto::ClickBotonVolver( wxCommandEvent& event )  {
	Close();
}

