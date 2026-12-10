#include "HijaMVAggProductoVend.h"
#include "Venta.h"
#include "Sistema.h"
#include "EstilosUI.h"
#include <wx/msgdlg.h>

HijaMVAggProductoVend::HijaMVAggProductoVend(wxWindow *parent, Sistema *sistema, Venta *venta): BaseMVAggProductoVend(parent), m_sistema(sistema), m_venta(venta), m_producto(nullptr){
	EstilosUI::AplicarTemaVentana(this);
	EstilosUI::EstilizarTitulo(m_staticText12);
	EstilosUI::EstilizarEtiqueta(m_staticText13, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText131, false, true);
	EstilosUI::EstilizarEtiqueta(m_staticText14, false, true);
	EstilosUI::EstilizarCombo(m_categoria);
	EstilosUI::EstilizarCampo(m_IDProdVend1, "Seleccione en tabla o ingrese ID");
	EstilosUI::EstilizarCampo(m_CantidadVend, "Ej: 1");
	EstilosUI::EstilizarTabla(m_TablaAggProductoVend, true);
	EstilosUI::EstilizarBotonPrimario(m_BotonAggProductoVend, 150);

	CargarGrillaProductos();
	
	m_categoria->SetValue("");
	CargarCategorias();
	m_idObservadorCategorias = m_sistema->SuscribirCambioCategorias([this]() {
		CargarCategorias();
		CargarGrillaProductos();
	});
	Layout();
}

void HijaMVAggProductoVend::CargarCategorias()
{
	wxString seleccionActual = m_categoria->GetValue();
	m_categoria->Clear();
	
	vector<string> categorias = m_sistema->ObtenerCategorias();
	for (size_t i = 0; i < categorias.size(); i++) {
		m_categoria->Append(categorias[i]);
	}
	
	int indice = wxNOT_FOUND;
	if (!seleccionActual.IsEmpty()) {
		indice = m_categoria->FindString(seleccionActual);
	}
	if (indice != wxNOT_FOUND) {
		m_categoria->SetSelection(indice);
	} else if (m_categoria->GetCount() > 0) {
		m_categoria->SetSelection(0);
	} else {
		m_categoria->SetValue("");
	}
}

HijaMVAggProductoVend::~HijaMVAggProductoVend()
{
	if (m_sistema != nullptr && m_idObservadorCategorias != -1) {
		m_sistema->DesuscribirCambioCategorias(m_idObservadorCategorias);
		m_idObservadorCategorias = -1;
	}
}


void HijaMVAggProductoVend::CargarGrillaProductos ( ) {
	if (m_TablaAggProductoVend->GetNumberRows() > 0) {
		m_TablaAggProductoVend->DeleteRows(0, m_TablaAggProductoVend->GetNumberRows());
	}
	vector<Producto> GrillaStock;
	bool seGuardo = m_sistema->ListarProductos(GrillaStock);
	
	for (int i = 0; i < GrillaStock.size(); i++)
	{
		Producto p = GrillaStock[i];
		
		m_TablaAggProductoVend->AppendRows(1);
		m_TablaAggProductoVend->SetCellValue(i, 0, wxString::Format("%d", p.GetID()));
		m_TablaAggProductoVend->SetCellValue(i, 1, wxString(p.GetNombre()));
		m_TablaAggProductoVend->SetCellValue(i, 2, wxString(p.GetCategoria()));
		m_TablaAggProductoVend->SetCellValue(i, 3, wxString::Format("%.2f", p.GetPrecio()));
		m_TablaAggProductoVend->SetCellValue(i, 4, wxString::Format("%d", p.GetStock()));
	}
	EstilosUI::AjustarTabla(m_TablaAggProductoVend, {0, 3, 4}, 4, 5);
}


void HijaMVAggProductoVend::ClickEnCelda(wxGridEvent& event)
{
	int fila = event.GetRow();
	if (fila < 0 || fila >= m_TablaAggProductoVend->GetNumberRows())
		return;
	
	int idProducto = wxAtoi(m_TablaAggProductoVend->GetCellValue(fila, 0));
	m_producto = m_sistema->BuscarProducto(idProducto);
	
	m_IDProdVend1->SetValue(wxString::Format("%d", idProducto));
	m_categoria->SetStringSelection(m_TablaAggProductoVend->GetCellValue(fila, 2));
	
	event.Skip();
}


///verificacion de producto que funciona
//void HijaMVAggProductoVend::ClickBotonAggProducto(wxCommandEvent& event)
//{
//	if (m_producto == nullptr)
//	{
//		wxMessageBox("No hay ningún producto seleccionado.");
//		return;
//	}
//	
//	m_cantidadCompra = wxAtoi(m_CantidadVend->GetValue());
//	
//	wxString mensaje;
//	
//	mensaje += "ID: " + wxString::Format("%d", m_producto->GetID()) + "\n";
//	mensaje += "Nombre: " + wxString(m_producto->GetNombre()) + "\n";
//	mensaje += "Categoria: " + wxString(m_producto->GetCategoria()) + "\n";
//	mensaje += "Precio: " + wxString::Format("%.2f", m_producto->GetPrecio()) + "\n";
//	mensaje += "Stock: " + wxString::Format("%d", m_producto->GetStock()) + "\n";
//	mensaje += "Cantidad: " + wxString::Format("%d", m_cantidadCompra);
//	
//	wxMessageBox(mensaje, "Producto seleccionado");
//}

void HijaMVAggProductoVend::ClickBotonAggProducto(wxCommandEvent& event)
{
	long idProducto = 0, cantidad = 0;
	
	if (!m_IDProdVend1->GetValue().ToLong(&idProducto) ||
		!m_CantidadVend->GetValue().ToLong(&cantidad) ||
		idProducto <= 0 || cantidad <= 0)
	{
		wxMessageBox(wxString::FromUTF8("Ingrese un ID y una cantidad válidos mayores a 0."));
		return;
	}
	
	Producto* prod = m_sistema->BuscarProducto(static_cast<int>(idProducto));
	if (prod == nullptr)
	{
		wxMessageBox("No existe un producto con ese ID.");
		return;
	}
	
	if (m_sistema->AgregarProductoAVenta(*m_venta, prod, static_cast<int>(cantidad)))
	{
		wxMessageBox("Producto agregado al ticket.");
		m_CantidadVend->Clear();
	}
	else
	{
		wxMessageBox("No hay stock suficiente para esa cantidad.");
	}
}


void HijaMVAggProductoVend::BuscarPorCategoria(wxCommandEvent& event)
{
	wxString categoria = m_categoria->GetValue();
	
	// Si está vacío, mostrar todos los productos
	if (categoria.IsEmpty())
	{
		CargarGrillaProductos();
		return;
	}
	
	// Limpiar la tabla
	if (m_TablaAggProductoVend->GetNumberRows() > 0)
	{
		m_TablaAggProductoVend->DeleteRows(0,m_TablaAggProductoVend->GetNumberRows());
	}
	
	vector<Producto> productos;
	m_sistema->ListarProductos(productos);
	
	int fila = 0;
	
	for (int i = 0; i < productos.size(); i++)
	{
		wxString catProducto = productos[i].GetCategoria();
		
		if (catProducto.CmpNoCase(categoria) == 0)
		{
			m_TablaAggProductoVend->AppendRows(1);
			
			m_TablaAggProductoVend->SetCellValue(fila, 0,wxString::Format("%d", productos[i].GetID()));
			
			m_TablaAggProductoVend->SetCellValue(fila, 1, productos[i].GetNombre());
			
			m_TablaAggProductoVend->SetCellValue(fila, 2, productos[i].GetCategoria() );
			
			m_TablaAggProductoVend->SetCellValue(fila, 3,wxString::Format("%.2f", productos[i].GetPrecio()));
			
			m_TablaAggProductoVend->SetCellValue(fila, 4,wxString::Format("%d", productos[i].GetStock()));
			
			fila++;
		}
	}
	EstilosUI::AjustarTabla(m_TablaAggProductoVend, {0, 3, 4}, 4, 5);
}

