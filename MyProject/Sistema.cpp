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
	memset(destino, 0, tamDestino); //funcion para establecer `limpiar` valores en la direccion de destino con el tamaño ya definido en `tamDestino`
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

//verifica si las respuestas puestas en olvidar contraseña son iguales a las establecidas anteriormente
bool Sistema::verificarRespuestasSeguridad(const string& respuesta1, const string& respuesta2) {
	ConfigAdmin cfg;
	if (!CargarConfigAdmin(cfg)) {
		return false;
	}
	return NormalizarRespuesta(respuesta1) == cfg.respuesta1 &&
	       NormalizarRespuesta(respuesta2) == cfg.respuesta2;
}

//actualiza la contraseña de administrador 
bool Sistema::actualizarPasswordAdmin(const string& nuevaPassword) {
	//verifica si nuevaPassword no es nulo o es >= 20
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

//actualiza los productos en el vector
void Sistema::ActualizarProductos() {
	m_listaProductos = m_gestorProducto.CargarLista();
}

/// -------------- FUNCIONES USUARIO -------------- ///

///Funcion agregar cliente
bool Sistema::agregarCliente (int id, string nombre, string email, string telefono) {
	
	if (m_gestor.existeID(id)) { //verifica si existe el cliente
		return false;
	} else {
		//si no esta creado
		Cliente c(id, nombre, email, telefono); //crea una instancia de cliente
		c.guardarArchivo(); //guarda el cliente en el archivo
		
		return true;
	}
}

///funcion para buscar cliente
Cliente Sistema::BuscarCliente(int Dni){
	Cliente encontrado = m_gestor.buscarCliente(Dni); //crea una instancia de cliente y lo busca por el dni
	
	if (encontrado.GetID() != 0) { //si el dni es distinto de cero
		//retorna el cliente encontrado
		return encontrado;
	} else {
		Cliente noEncontrado(0, "", "", ""); //si no lo encontro crea una instancia de cliente vacio
		return noEncontrado; //retorna el cliente vacio
	}
}

///Funcion buscar dni para vender
bool Sistema::verificarDniVenta(int dni) {
	Cliente clienteVenta = m_gestor.buscarCliente(dni);
	
	if (clienteVenta.GetID() == 0) {
		return false;
	}else {
		return true;
	}
}

//guarda las categorias en un vector
vector<string> Sistema::ObtenerCategorias() {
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
	// Copiamos la lista por si un observador se desuscribe durante la notificacion
	vector<ObservadorCategorias> copia = m_observadoresCategorias;
	for (size_t i = 0; i < copia.size(); i++) {
		if (copia[i].callback) {
			copia[i].callback();
		}
	}
}

//busca un producto por el id y retorna el producto
Producto* Sistema::BuscarProducto(int idProducto) {
	for (int i = 0; i < m_listaProductos.size(); i++) {
		if (m_listaProductos[i].GetID() == idProducto) {
			//retorna la direccion de memoria donde esta el producto
			return &m_listaProductos[i];
		}
	}
	
	return nullptr;
}

//retorna true cuando es mayor que 0
bool Sistema::CantidadValida (int cantidad) {
	return cantidad > 0;
}

//retorna la cantidad de un producto agregado en la venta
int Sistema::ObtenerCantidadProductoEnVenta (Venta &venta, int idProducto) {
	vector<DetalleVenta> detalles = venta.GetDetalles(); //crea un vector y lo carga con los detalles de la venta
	
	for(int i = 0; i < detalles.size(); i++) { //recorre el vector
		if(detalles[i].GetProducto()->GetID() == idProducto) { //busca el producto por el id
			return detalles[i].GetCantidad(); //si lo encuentra retorna la cantidad de ese producto
		}
	}
	return 0;
}

//retorna true si hay stock disponible para poder seguir agregando al carrito
bool Sistema::HayStockDisponible (Venta &venta, Producto *producto, int cantidad) {
	if(producto == NULL) {
		return false;
	}
	//guarda la cantidad de productos que ya hay en el carrito
	int cantidadEnVenta = ObtenerCantidadProductoEnVenta(venta, producto->GetID());
	//verifica que la cantidad que pide + la que hay en el carrito sea menor o igual al stock de la tienda
	return (cantidad + cantidadEnVenta) <= producto->GetStock();
}

//retorna true si se pudo agregar un producto a la venta 
bool Sistema::AgregarProductoAVenta (Venta &venta, Producto *producto, int cantidad) {
	if(producto == NULL){
		return false;
	}
	
	if(!CantidadValida(cantidad)){
		return false;
	}
	
	if(!HayStockDisponible(venta, producto, cantidad)){
		return false;
	}
	
	venta.AgregarProducto(producto, cantidad);
	return true;
}

//retorna true si se pudo quitar un producto de la venta 
bool Sistema::QuitarProductoDeVenta (Venta &venta, int idProducto, int cantidad) {
	return venta.QuitarProducto(idProducto, cantidad);
}

//confirma la venta realizada
bool Sistema::ConfirmarVenta (Venta &venta) {
	venta.ConfirmarVenta();	
	return true;
}

///retorna true si el vector de clientes no esta vacio
bool Sistema::ListarClientes(vector<Cliente> &clientes) {
	Cliente c;
	clientes = c.cargarLista(); //carga los clientes en el vector
	
	return !clientes.empty(); //verifica si el vector esta vacio
}

///retorna true si el vector de productos no esta vacio
bool Sistema::ListarProductos(vector<Producto> &productos) {
	Producto p;
	productos = p.CargarLista(); //carga los productos en el vector
	
	return !productos.empty(); //verifica si el vector esta vacio
}

///Funcion Modificar Cliente
bool Sistema::ModificarCliente(int dni, string nombre, string email, string telefono) {
	Cliente cliente = BuscarCliente(dni); //busca el cliente por el dni
	
	if (cliente.GetID() == 0) { 
		return false;
	} 
	return m_gestor.modificarCliente(dni,nombre,email,telefono); //si lo encuentra modifica el cliente
}

//Agregar Producto al stock
bool Sistema::AgregarProductoAdmin(int id, int stock, string nombre, string categoria, double precio) {
	Producto p(id,nombre,categoria,precio,stock); //crea un producto y lo rellena con los atributos de la funcion
	
	if (p.GuardarEnArchivo()) { //si se pudo guardar en el archivo
		ActualizarProductos(); //actualiza todos los productos
		NotificarCambioCategorias();
		return true; 
	}
	return false;
}

//Quitar Producto del stock
bool Sistema::QuitarProductoAdmin(int idProducto) {
	m_stock.CargarStock(); //carga el stock
	if (m_stock.EliminarProducto(idProducto)) { //si se elimina el producto 
		m_stock.GuardarStock(); //guarda todo el stock
		ActualizarProductos(); //actualiza los productos
		NotificarCambioCategorias();
		return true;
	} else {
		return false;
	}
}

//Ver Ventas 
vector<Venta> Sistema::VerVentas() {
	vector<Venta> ventas = m_venta.CargarVentas(); //carga las ventas en un vector
	return ventas; //retorna el vector
}

//Ver productos con stock bajo
vector<Producto> Sistema::StockBajo() {
	m_stock.CargarStock(); //carga todo el stock
	return m_stock.VerificarStockBajo(); //retorna el vector con el stock bajo
}

///cantidad de ventas por mes
bool Sistema::cantidadVentasMes(int contadorMeses[], double totalDineroMeses[]){
	Venta v(0, nullptr); //crea una instancia de ventas
	vector<Venta> ventas = v.CargarVentas(); //carga las ventas en un vector
	
	if (ventas.empty()) //si el vector esta vacio
		return false;
	
	for (int i = 0; i < 12; i++) { //le asigna 0 a contadorMeses y a totalDineroMeses
		contadorMeses[i] = 0;
		totalDineroMeses[i] = 0;
	}
	
	for (auto &venta : ventas) { //contador de mes de la venta
		string fecha = venta.Getfecha(); //obtiene la fecha 
		
		if (fecha.length() >= 6) { 
			int mes = stoi(fecha.substr(3,2)); //convierte el string a int
			
			if (mes >= 1 && mes <= 12) { 
				contadorMeses[mes-1]++; //cuenta los meses del año
				totalDineroMeses[mes-1] += venta.Gettotal(); //suma el total de la venta en el mes
			}
		}
	}
	
	return true;
}
//elimina una categoria
int Sistema::EliminarCategoria (string categoria) {
	Stock stock;//instancio stock
	
	stock.CargarStock();//carga en memoria los productos guardados en el archivo de stock
	//elimina del stock todos los productos que pertenecen a la categoria recibida
	int cantidad = stock.EliminarCategoria(categoria);
	//verifica que sea mayor a cero y guarda los productos que fueron eliminados
	if(cantidad > 0) {
		stock.GuardarStock();
		ActualizarProductos();
		NotificarCambioCategorias();//notifica que se borro
	}
	
	return cantidad;//devuelve la cantidad de productos modificados
}


///editar producto
bool Sistema::BuscarProducto (int id, Producto & producto) {
	return m_gestorProducto.BuscarProducto(id, producto);//delega la busqueda al gestor producto
}
//modifica los datos de un producto existente
bool Sistema::EditarProducto (Producto & producto) {
	if (m_gestorProducto.EditarProducto(producto)) {//delega la edicion del producto a gestor producto
		ActualizarProductos();//actualiza la lista de producto con los datos modificados
		NotificarCambioCategorias();//notifica que se actualizo
		return true;
	}
	return false;//si no se pudo editar el producto, devuelve false
}

