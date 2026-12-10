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
#include <cctype>
#include <iomanip>
using namespace std;

namespace {

struct ConfigAdmin {
	char password[20];
	int pregunta1;
	int pregunta2;
	char respuesta1[50];
	char respuesta2[50];
};

string NormalizarRespuesta(const string& texto) {
	size_t inicio = 0;
	while (inicio < texto.size() && isspace(static_cast<unsigned char>(texto[inicio]))) {
		inicio++;
	}
	size_t fin = texto.size();
	while (fin > inicio && isspace(static_cast<unsigned char>(texto[fin - 1]))) {
		fin--;
	}
	string resultado = texto.substr(inicio, fin - inicio);
	for (size_t i = 0; i < resultado.size(); i++) {
		resultado[i] = static_cast<char>(tolower(static_cast<unsigned char>(resultado[i])));
	}
	return resultado;
}

void CopiarCadenaFija(char* destino, size_t tamDestino, const string& origen) {
	memset(destino, 0, tamDestino);
	strncpy(destino, origen.c_str(), tamDestino - 1);
	destino[tamDestino - 1] = '\0';
}

bool CargarConfigAdmin(ConfigAdmin& cfg) {
	ifstream archivo("config.dat", ios::binary);
	if (!archivo.is_open()) {
		return false;
	}
	memset(&cfg, 0, sizeof(cfg));
	archivo.read(reinterpret_cast<char*>(&cfg), sizeof(cfg));
	if (archivo.gcount() != sizeof(cfg)) {
		return false;
	}
	cfg.password[sizeof(cfg.password) - 1] = '\0';
	cfg.respuesta1[sizeof(cfg.respuesta1) - 1] = '\0';
	cfg.respuesta2[sizeof(cfg.respuesta2) - 1] = '\0';

	if (cfg.password[0] == '\0' || cfg.respuesta1[0] == '\0' || cfg.respuesta2[0] == '\0') {
		return false;
	}
	if (cfg.pregunta1 < 0 || cfg.pregunta1 >= 3 || cfg.pregunta2 < 0 || cfg.pregunta2 >= 3) {
		return false;
	}
	return cfg.pregunta1 != cfg.pregunta2;
}

bool GuardarConfigAdmin(const ConfigAdmin& cfg) {
	ofstream crear("config.dat", ios::binary | ios::trunc);
	if (!crear.is_open()) {
		return false;
	}
	crear.write(reinterpret_cast<const char*>(&cfg), sizeof(cfg));
	return crear.good();
}

} // namespace

// ---------------- CONSTRUCTOR ----------------
Sistema::Sistema():m_venta(0, nullptr){
	m_listaProductos = m_gestorProducto.CargarLista();
}

// ---------------- LOGIN ----------------

vector<string> Sistema::ObtenerPreguntasSeguridad() {
	return {
		"\302\277Cu\303\241l era el nombre de tu primera mascota?",
		"\302\277En qu\303\251 ciudad naciste?",
		"\302\277Cu\303\241l es tu comida favorita?"
	};
}

bool Sistema::existePasswordAdmin() {
	ConfigAdmin cfg;
	return CargarConfigAdmin(cfg);
}

bool Sistema::crearPasswordAdmin(const string& password, int pregunta1, const string& respuesta1, int pregunta2, const string& respuesta2) {
	if (password.empty() || password.size() >= 20) {
		return false;
	}
	if (pregunta1 < 0 || pregunta1 >= 3 || pregunta2 < 0 || pregunta2 >= 3 || pregunta1 == pregunta2) {
		return false;
	}

	string resp1Norm = NormalizarRespuesta(respuesta1);
	string resp2Norm = NormalizarRespuesta(respuesta2);
	if (resp1Norm.empty() || resp1Norm.size() >= 50 || resp2Norm.empty() || resp2Norm.size() >= 50) {
		return false;
	}

	ConfigAdmin cfg = {};
	CopiarCadenaFija(cfg.password, sizeof(cfg.password), password);
	cfg.pregunta1 = pregunta1;
	cfg.pregunta2 = pregunta2;
	CopiarCadenaFija(cfg.respuesta1, sizeof(cfg.respuesta1), resp1Norm);
	CopiarCadenaFija(cfg.respuesta2, sizeof(cfg.respuesta2), resp2Norm);

	return GuardarConfigAdmin(cfg);
}

bool Sistema::verificarPassword(const string& password) {
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	return password == cfg.password;
}

bool Sistema::obtenerPreguntasConfiguradas(int& pregunta1, int& pregunta2) {
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	pregunta1 = cfg.pregunta1;
	pregunta2 = cfg.pregunta2;
	return true;
}

bool Sistema::verificarRespuestasSeguridad(const string& respuesta1, const string& respuesta2) {
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	return NormalizarRespuesta(respuesta1) == cfg.respuesta1 &&
	       NormalizarRespuesta(respuesta2) == cfg.respuesta2;
}

bool Sistema::actualizarPasswordAdmin(const string& nuevaPassword) {
	if (nuevaPassword.empty() || nuevaPassword.size() >= 20) {
		return false;
	}
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	CopiarCadenaFija(cfg.password, sizeof(cfg.password), nuevaPassword);
	return GuardarConfigAdmin(cfg);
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

int Sistema::SuscribirCambioCategorias(const function<void()>& callback) {
	if (!callback) return -1;
	int id = m_siguienteIdObservador++;
	m_observadoresCategorias.push_back({id, callback});
	return id;
}

void Sistema::DesuscribirCambioCategorias(int idObservador) {
	for (size_t i = 0; i < m_observadoresCategorias.size(); i++) {
		if (m_observadoresCategorias[i].id == idObservador) {
			m_observadoresCategorias.erase(m_observadoresCategorias.begin() + i);
			return;
		}
	}
}

void Sistema::NotificarCambioCategorias() {
	// Copiamos la lista por si un observador se desuscribe durante la notificación
	vector<ObservadorCategorias> copia = m_observadoresCategorias;
	for (size_t i = 0; i < copia.size(); i++) {
		if (copia[i].callback) {
			copia[i].callback();
		}
	}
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
	
	if (p.GuardarEnArchivo()) {
		ActualizarProductos();
		NotificarCambioCategorias();
		return true;
	}
	return false;
}

//Quitar Producto
bool Sistema::QuitarProductoAdmin(int idProducto) {
	m_stock.CargarStock();
	if (m_stock.EliminarProducto(idProducto)) {
		m_stock.GuardarStock();
		ActualizarProductos();
		NotificarCambioCategorias();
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
	
	if(cantidad > 0) {
		stock.GuardarStock();
		ActualizarProductos();
		NotificarCambioCategorias();
	}
	
	return cantidad;
}


///editar producto
bool Sistema::BuscarProducto (int id, Producto & producto) {
	return m_gestorProducto.BuscarProducto(id, producto);
}

bool Sistema::EditarProducto (Producto & producto) {
	if (m_gestorProducto.EditarProducto(producto)) {
		ActualizarProductos();
		NotificarCambioCategorias();
		return true;
	}
	return false;
}

