#include "Producto.h"
#include <fstream>
#include <sstream>
using namespace std;


Producto::Producto (int ID, string nombre, string categoria, double precio, int stock) {
	m_ID = ID;
	m_nombre = nombre;
	m_categoria = categoria;
	m_precio = precio;
	m_stock = stock;
}

// getters - metodos para obtener el valor
int Producto::GetID( ) {
	return m_ID;
}
string Producto::GetNombre ( ) {
	return m_nombre;
}
string Producto::GetCategoria() {
	return m_categoria;
}
double Producto::GetPrecio ( ) {
	return m_precio;
}
int Producto::GetStock ( ) {
	return m_stock;
}

// setters- metodos de escritura
void Producto::SetNombre (string nombre) {
	m_nombre = nombre;
}
void Producto::SetPrecio (double precio) {
	m_precio = precio;
}
void Producto::SetCategoria(string categoria) {
	m_categoria = categoria;
}
void Producto::setStock (int stockNuevo) {
	m_stock = stockNuevo;
}

//aumenta el stock
void Producto::AumentarStock (int cantidad) {
	m_stock +=cantidad;
}

//disminuye el stock 
bool Producto::DisminuirStock (int cantidad) {
	if(cantidad <= m_stock){
		m_stock -= cantidad;
		return true;
	}
	return false;
}

//consulta si hay stock
bool Producto::HayStock(int cantidad) {
	return cantidad <= m_stock;
}

//abre el txt y separa los valores con ;
bool Producto::GuardarEnArchivo() {
	ofstream archivo("productos.txt", ios::app);//banderas para poder agregar informacion al final sin borrar lo anterior
	if (!archivo.is_open()) {
		return false;
	}else {
		archivo << m_ID << ";"
			<< m_nombre << ";"
			<< m_categoria << ";"
			<< m_precio << ";"
			<< m_stock << endl;
		archivo.close();
		return true;
	}
}

//lee el archivo y lo guarda en un vector de la clase
void Producto::GuardarLista (vector<Producto> & productos) {
	ofstream archivo("productos.txt");
	if (archivo.is_open()) {
		for (auto &p : productos) {
			archivo << p.m_ID << ";"
				<< p.m_nombre << ";"
				<< p.m_categoria << ";"
				<< p.m_precio << ";"
				<< p.m_stock << endl;
		}
		archivo.close();
	}
}

//lee el archivo y lo carga en un vector de productos
vector<Producto> Producto::CargarLista() {
	vector<Producto> productos;
	ifstream archivo("productos.txt");
	
	if (archivo.is_open()) {
		//variable cebo para recorrer el archivo
		string linea;
		
		while (getline(archivo, linea)) {
			int id, stock;
			double precio;
			string nombre;
			string categoria;
			
			//busca hasta el primer ; y guarda la pos
			size_t p1 = linea.find(';');
			//saltea la primer pos y busca hasta el segundo ;
			size_t p2 = linea.find(';', p1 + 1);
			size_t p3 = linea.find(';', p2 + 1);
			size_t p4 = linea.find(';', p3 + 1);
			
			//verifica si los valores son nulos
			if (p1 == string::npos || p2 == string::npos ||
				p3 == string::npos || p4 == string::npos)
				continue;
			
			//convierte a int y adentro substrae lo que esta antes del ;
			id = stoi(linea.substr(0, p1));
			//substrae lo que esta entre el primer ; y el segundo ;
			nombre = linea.substr(p1 + 1, p2 - p1 - 1);
			//substrae lo que esta entre el tercero ; y el cuarto ;
			categoria = linea.substr(p2 + 1, p3 - p2 - 1);
			precio = stod(linea.substr(p3 + 1, p4 - p3 - 1));
			stock = stoi(linea.substr(p4 + 1));
			
			//guarda el producto en el vector
			productos.push_back(Producto(id, nombre, categoria, precio, stock));
		}
		
		archivo.close();
	}
	
	return productos;
}

//carga las categorias en un vector
vector<string> Producto::CargarCategorias() {
	vector<string> categorias;
	ifstream archivo("productos.txt");
	if (!archivo.is_open()) {
		return categorias;
	}
	
	//variable cebo
	string linea;
	
	//recorre el archivo con la variable
	while (getline(archivo, linea)) {
		if (linea.empty()) continue;
		//va guardando todo dentro de una cadena de texto
		stringstream ss(linea);
		
		string id, nombre, categoria, precio, stock;
		
		//obtenemos cada dato por separado por ;
		getline(ss, id, ';');
		getline(ss, nombre, ';');
		getline(ss, categoria, ';');
		getline(ss, precio, ';');
		getline(ss, stock, ';');
		
		//Recortar espacios y saltos de linea (\r) en los extremos
		size_t inicio = categoria.find_first_not_of(" \t\r\n");
		if (inicio == string::npos) continue;
		size_t fin = categoria.find_last_not_of(" \t\r\n");
		categoria = categoria.substr(inicio, fin - inicio + 1);
		
		bool existe = false;
		//verifica si la categoria leida ya esta en el vector
		for (size_t i = 0; i < categorias.size(); i++) {
			if (categorias[i] == categoria) {
				existe = true;
				break;
			}
		}
		//si no existe lo guarda
		if (!existe) {
			categorias.push_back(categoria);
		}
	}
	
	archivo.close();
	
	return categorias;
}

//busca un producto por el id en el vector
bool Producto::BuscarProducto(int id, Producto &productoEncontrado) {
	vector<Producto> productos = CargarLista();
	
	for (auto &producto : productos) {
		if (producto.GetID() == id) {
			productoEncontrado = producto;
			return true;
		}
	}
	return false;
}

//busca el producto a editar y lo reescribe
bool Producto::EditarProducto(Producto& productoEditado) {
	vector<Producto> productos = CargarLista();
	
	for (auto &producto : productos){
		if (producto.GetID() == productoEditado.GetID()){
			producto = productoEditado;
			
			GuardarLista(productos);
			return true;
		}
	}
	return false;
}

//busca el producto por el id para saber si existe
bool Producto::ExisteProducto(int id) {
	vector<Producto> productos = CargarLista();
	
	for (int i = 0; i < productos.size(); i++) {
		if (productos[i].GetID() == id) {
			return true;
		}
	}
	return false;
}
