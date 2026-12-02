#include "Sistema.h"
#include <iostream>
#include <vector>

#include "Cliente.h"
#include "Producto.h"
#include "Venta.h"
#include "Stock.h"
#include "DetalleVenta.h"

#include <fstream>
#include <cstring>
#include <iomanip>
using namespace std;

// ---------------- CONSTRUCTOR ----------------
Sistema::Sistema():m_venta(0, nullptr){
	m_listaProductos = m_gestorProducto.CargarLista();
}

// ---------------- LOGIN ----------------

bool Sistema::verificarPassword(string& password){
	
	char passwordAdmin[20];
	
	ifstream archivo("config.dat", ios::binary);
	
	// Si el archivo no existe, crear la contraseña
	if (!archivo) {
		
		cout << "No existe una contraseña de administrador." << endl;
		cout << "Cree una nueva contraseña: ";
		
		cin >> passwordAdmin;
		
		ofstream crear("config.dat", ios::binary);
		crear.write(reinterpret_cast<char*>(passwordAdmin), sizeof(passwordAdmin));
		crear.close();
		
		archivo.open("config.dat", ios::binary);
	}
	
	archivo.read(reinterpret_cast<char*>(passwordAdmin), sizeof(passwordAdmin));
	archivo.close();
	
	cout << "Ingrese password de administrador: ";
	
	return password == passwordAdmin;
}

// ---------------- PASSWORD ADMIN ----------------

void Sistema::ActualizarProductos() {
	m_listaProductos = m_gestorProducto.CargarLista();
}

/// -------------- FUNCIONES USUARIO -------------- ///

///Funcion agregar cliente
bool Sistema::agregarCliente (int id, string nombre, string email, string telefono) {
	
	if (m_gestor.existeID(id)) {
		return false;
	} else {
		
		Cliente c(id, nombre, email, telefono);
		c.guardarArchivo();
		
		return true;
	}
}


///funcion para buscar cliente
Cliente Sistema::BuscarCliente(int Dni){
	
	Cliente encontrado = m_gestor.buscarCliente(Dni);
	
	if (encontrado.GetID() != 0) {
		
		return encontrado;
		
	}
	else {
		Cliente noEncontrado(0, "", "", "");
		return noEncontrado;
	}
}


///Funcion buscar dni para vender
bool Sistema::verificarDniVenta(int dni) {
	
	Cliente clienteVenta = m_gestor.buscarCliente(dni);
	
	if (clienteVenta.GetID() == 0) {
		return false;
	}else{
		return true;
	}

}

///funciones para realizar una venta

vector<string> Sistema::ObtenerCategorias()
{
	return m_gestorProducto.CargarCategorias();
}

bool Sistema::ObtenerCategoriaSeleccionada (const vector<string> & categorias, int opcion, string & categoria) {
	if(opcion < 1 || opcion > categorias.size())
	{
		return false;
	}
	
	categoria = categorias[opcion - 1];
	
	return true;
}

vector<Producto*> Sistema::ObtenerProductosPorCategoria(string categoria) {
	
	vector<Producto*> productos;
	
	for (int i = 0; i < m_listaProductos.size(); i++) {
		
		if (m_listaProductos[i].GetCategoria() == categoria) {
			
			productos.push_back(&m_listaProductos[i]);
		}
	}
	
	return productos;
}

Producto* Sistema::BuscarProducto(int idProducto) {
	
	for (int i = 0; i < m_listaProductos.size(); i++) {
		
		if (m_listaProductos[i].GetID() == idProducto) {
			
			return &m_listaProductos[i];
		}
	}
	
	return NULL;
}

bool Sistema::ProductoPerteneceCategoria (Producto * producto, string categoria) {
	if(producto == NULL)
	{
		return false;
	}
	
	return producto->GetCategoria() == categoria;
}

bool Sistema::CantidadValida (int cantidad) {
	return cantidad > 0;
}


int Sistema::ObtenerCantidadProductoEnVenta (Venta & venta, int idProducto) {
	vector<DetalleVenta> detalles = venta.GetDetalles();
	
	for(int i = 0; i < detalles.size(); i++)
	{
		if(detalles[i].GetProducto()->GetID() == idProducto)
		{
			return detalles[i].GetCantidad();
		}
	}
	
	return 0;
}

bool Sistema::HayStockDisponible (Venta & venta, Producto * producto, int cantidad) {
	if(producto == NULL)
	{
		return false;
	}

	int cantidadEnVenta = ObtenerCantidadProductoEnVenta(venta, producto->GetID());

	return (cantidad + cantidadEnVenta)
		<= producto->GetStock();
}

bool Sistema::AgregarProductoAVenta (Venta & venta, Producto * producto, int cantidad) {
	if(producto == NULL)
	{
		return false;
	}
	
	if(!CantidadValida(cantidad))
	{
		return false;
	}
	
	if(!HayStockDisponible(venta, producto, cantidad))
	{
		return false;
	}
	
	venta.AgregarProducto(producto, cantidad);
	
	return true;
}

bool Sistema::QuitarProductoDeVenta (Venta & venta, int idProducto, int cantidad) {
	return venta.QuitarProducto(idProducto, cantidad);
}

bool Sistema::ConfirmarVenta (Venta & venta) {
	venta.ConfirmarVenta();
	
	return true;
}

string Sistema::ObtenerTicket (Venta & venta) {
	return venta.MostrarTicket();
}

double Sistema::ObtenerTotalVenta(Venta &venta) {
	venta.CalcularTotal();
	return venta.Gettotal();
}

///Funcion Listar Clientes
bool Sistema::ListarClientes(vector<Cliente> &clientes) {
	
	Cliente c;
	clientes = c.cargarLista();
	
	return !clientes.empty();
}

///Ver stock
bool Sistema::ListarProductos(vector<Producto> &productos) {
	
	Producto p;
	productos = p.CargarLista();
	
	return !productos.empty();
}

///Funcion Modificar Cliente
bool Sistema::ModificarCliente(int dni, string nombre, string email, string telefono) {
	Cliente cliente = BuscarCliente(dni);
	
	if (cliente.GetID() == 0) {
		return false;
	} 
	return m_gestor.modificarCliente(dni,nombre,email,telefono);
}

/// -------------- FUNCIONES ADMIN -------------- ///

//Agregar Producto
bool Sistema::AgregarProductoAdmin(int id, int stock, string nombre, string categoria, double precio) {
	
	Producto p(id,nombre,categoria,precio,stock);
	
	return p.GuardarEnArchivo();
}

//Quitar Producto
bool Sistema::QuitarProductoAdmin(int idProducto) {
	m_stock.CargarStock();
	if (m_stock.EliminarProducto(idProducto)) {
		m_stock.GuardarStock();
		return true;
	} else {
		return false;
	}
}

//Ver Ventas
vector<Venta> Sistema::VerVentas() {
	vector<Venta> ventas = m_venta.CargarVentas();
	return ventas;
}

//Ver productos con stock bajo
vector<Producto> Sistema::StockBajo() {
	m_stock.CargarStock();
	return m_stock.VerificarStockBajo();
}


///cantidad de ventas por mes
bool Sistema::cantidadVentasMes(int contadorMeses[], double totalDineroMeses[])
{
	Venta v(0, nullptr);
	vector<Venta> ventas = v.CargarVentas();
	
	if (ventas.empty())
		return false;
	
	for (int i = 0; i < 12; i++) {
		contadorMeses[i] = 0;
		totalDineroMeses[i] = 0;
	}
	
	for (auto &venta : ventas) {
		string fecha = venta.Getfecha();
		
		if (fecha.length() >= 6) {
			int mes = stoi(fecha.substr(3,2));
			
			if (mes >= 1 && mes <= 12) {
				contadorMeses[mes-1]++;
				totalDineroMeses[mes-1] += venta.Gettotal();
			}
		}
	}
	
	return true;
}

int Sistema::EliminarCategoria (string categoria) {
	Stock stock;
	
	stock.CargarStock();
	
	int cantidad = stock.EliminarCategoria(categoria);
	
	if(cantidad > 0)
		stock.GuardarStock();
	
	return cantidad;
}


///editar producto
bool Sistema::BuscarProducto (int id, Producto & producto) {
	return m_gestorProducto.BuscarProducto(id, producto);
}

bool Sistema::EditarProducto (Producto & producto) {
	return m_gestorProducto.EditarProducto(producto);
}

