#include "Sistema.h"
#include <vector>

#include "Cliente.h"
#include "Producto.h"
#include "Venta.h"
#include "Stock.h"
#include "DetalleVenta.h"

#include <fstream>
#include <cstring>
#include <cctype>
using namespace std;

namespace { //todo lo que esta aca adentro son metodos de sistema.cpp, esto hace que ningun otro archivo pueda acceder a estos metodos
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
	memset(destino, 0, tamDestino); //funcion para esteblecer `limpiar` valores en la direccion de destino con el tamaño ya definido en `tamDestino`
	strncpy(destino, origen.c_str(), tamDestino - 1);  //copia los caracteres desde origen hasta destino
	destino[tamDestino - 1] = '\0'; //verifica que el ultimo caracter sea el fin de la cadena en c++
}

bool CargarConfigAdmin(ConfigAdmin& cfg) { //carga la configuracion para el admin
	ifstream archivo("config.dat", ios::binary);
	if (!archivo.is_open()) {
		return false;
	}
	
	memset(&cfg, 0, sizeof(cfg));//limpia toda la estructura de configuracion y pone en 0 antes de leer
	archivo.read(reinterpret_cast<char*>(&cfg), sizeof(cfg)); //lee
	if (archivo.gcount() != sizeof(cfg)) { //gcount devuelve la cantidad de caracteres leidos y si pasa que no es igual al tamaño en bytes del cfg, algo raro esta pasando y retorna false
		return false;
	}
	cfg.password[sizeof(cfg.password) - 1] = '\0';
	cfg.respuesta1[sizeof(cfg.respuesta1) - 1] = '\0';
	cfg.respuesta2[sizeof(cfg.respuesta2) - 1] = '\0'; //pone en valor nulo los ultimos caracteres

	if (cfg.password[0] == '\0' || cfg.respuesta1[0] == '\0' || cfg.respuesta2[0] == '\0') {
		return false;
	}
	if (cfg.pregunta1 < 0 || cfg.pregunta1 >= 3 || cfg.pregunta2 < 0 || cfg.pregunta2 >= 3) {
		return false; //retorna false si en las elecciones de opciones el valor es negativo o es mayor que lo esperado o el archivo esta corrupto
	}
	
	if (cfg.pregunta1 != cfg.pregunta2) {
		return true;
	} else {
		return false;
	}
}

bool GuardarConfigAdmin(const ConfigAdmin& cfg) { //guarda la configuracion en el archivo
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
		" Cual era el nombre de tu primera mascota?",
		" En que ciudad naciste?",
		" Cual es tu comida favorita?"
	};
}

bool Sistema::existePasswordAdmin() {//verifica existencia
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
	CopiarCadenaFija(cfg.password, sizeof(cfg.password), password);//(establece la ubi dentro del struct, calcula el espacio en bytes, lo que se va a copiar)
	cfg.pregunta1 = pregunta1; 
	cfg.pregunta2 = pregunta2;//asigna las preguntas elegidas (para el recupero)
	CopiarCadenaFija(cfg.respuesta1, sizeof(cfg.respuesta1), resp1Norm); 
	CopiarCadenaFija(cfg.respuesta2, sizeof(cfg.respuesta2), resp2Norm);//asigna las respuestas a las preguntas de respaldo

	return GuardarConfigAdmin(cfg); //guarda la configuracion
}

bool Sistema::verificarPassword(const string& password) {
	ConfigAdmin cfg; //instancia de struct
	if (!CargarConfigAdmin(cfg)) { //verifica con ayuda del metodo CargarConfigAdmin todo lo necesario
		return false; //Si hubo algun error, retorna false
	}
	return password == cfg.password; //en este caso si es true, ingresa. si la contraseña no es igual a la guardada, retorna false
}

bool Sistema::obtenerPreguntasConfiguradas(int& pregunta1, int& pregunta2) {
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	pregunta1 = cfg.pregunta1; 
	pregunta2 = cfg.pregunta2;//copia pregunta 1 y 2 por referencia en la variable pasada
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
	// Copiamos la lista por si un observador se desuscribe durante la notificaciÃ³n
	vector<ObservadorCategorias> copia = m_observadoresCategorias;
	for (size_t i = 0; i < copia.size(); i++) {
		if (copia[i].callback) {
			copia[i].callback();
		}
	}
}

Producto* Sistema::BuscarProducto(int idProducto) {
	
	for (int i = 0; i < m_listaProductos.size(); i++) {
		
		if (m_listaProductos[i].GetID() == idProducto) {
			
			return &m_listaProductos[i];
		}
	}
	
	return NULL;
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

