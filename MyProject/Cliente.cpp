#include "Cliente.h"
#include <fstream>

using namespace std;

// constructor correcto
Cliente::Cliente(int id, string nombre, string email, string telefono) {
	m_ID = id;
	m_nombre = nombre;
	m_email = email;
	m_telefono = telefono;
	//Crea el archivo para guardar los datos de los clientes
	m_archivoCliente = "Clientes.dat";
}

// getters - metodos para obtener el valor
int Cliente::GetID() {
	return m_ID;
}

string Cliente::getNombre() {
	return m_nombre;
}
string Cliente::getEmail() {
	return m_email;
}
string Cliente::getTelefono() {
	return m_telefono;
}


// setters- metodos de escritura
void Cliente::setID(int id) {
	m_ID = id;
}
void Cliente::setNombre(string nombre) {
	m_nombre = nombre;
}
void Cliente::setTelefono(string telefono) {
	m_telefono = telefono;
}
// setter email
void Cliente::setEmail(string email) {
	m_email = email;
}

// guardar binario
void Cliente::guardarArchivo() {
	//abre el archivo en modo lectura
	
	ofstream archivo(m_archivoCliente, ios::binary | ios::app);//banderas para poder agregar informacion al final sin borrar lo anterior
	
	if (!archivo.is_open()) {
		return;
	}
	//crea una variable de cebo para poder moverte dentro del archivo 
	int largo;
	//prepara la instancia de archivo para escribirla
	archivo.write((char*)&m_ID, sizeof(int));
	//reconoce el largo del nombre del cliente ingresado
	largo = m_nombre.size();
	archivo.write((char*)&largo, sizeof(int));
	archivo.write(m_nombre.c_str(), largo);
	//reconoce el largo del email del cliente ingresado
	largo = m_email.size();
	archivo.write((char*)&largo, sizeof(int));
	archivo.write(m_email.c_str(), largo);
	//reconoce el largo del telefono del cliente ingresado
	largo = m_telefono.size();
	archivo.write((char*)&largo, sizeof(int));
	archivo.write(m_telefono.c_str(), largo);
	//cierra el archivo
	archivo.close();
}

// cargar lista
vector<Cliente> Cliente::cargarLista() {
	//crea un vector para cargar la lista renovada
	vector<Cliente> lista;
	ifstream archivo("Clientes.dat", ios::binary);
	//en caso de no poder abrirse el archivo, devuelve la lista ya guardada anteriormente
	if (!archivo.is_open()) {
		return lista;
	}
	//crea un while para poder recorrer el archivo, leerlo 
	while (true) {
		//crea variables cebo para ir usando al leer el archivo
		int id;
		int largo;
		string nombre;
		string email;
		string telefono;
		//verificacion de lectura
		if (!archivo.read((char*)&id, sizeof(int))) {
			break;
		}
		
		//establece un rango de cuantas letras tiene el nombre a continuacion
		archivo.read((char*)&largo, sizeof(int));
		if (largo < 0 || largo > 1000) { //verificacion de tamaño absurdo, o muy largo o numeros en negativo
			break;
		}
		nombre.resize(largo); //ajusta el string al tamaño exacto del nombre leido
		archivo.read(&nombre[0], largo); //lee del archivo el nombre y lo copia dentro de la variable
		
		
		archivo.read((char*)&largo, sizeof(int));
		if (largo < 0 || largo > 1000) {
			break;
		}
		email.resize(largo);
		archivo.read(&email[0], largo);
		
		archivo.read((char*)&largo, sizeof(int));
		if (largo < 0 || largo > 1000) {
			break;
		}
		telefono.resize(largo);
		archivo.read(&telefono[0], largo);
		
		Cliente c(id, nombre, email, telefono);
		lista.push_back(c);//carga todo dentro del vector
	}
	
	archivo.close();
	return lista;
}


// buscar cliente
Cliente Cliente::buscarCliente(int id) {
	//usa el metodo para cargar la lista en el vector
	vector<Cliente> lista = cargarLista();
	//lo recorre con un for hasta encontrar el id
	for (int i = 0; i < lista.size(); i++) {
		if (lista[i].GetID() == id) {
			return lista[i];//devuelve el cliente encontrado 
		}
	}
	//Si no lo encuentra, devuelve un cliente vacio
	return Cliente();
}


// evitar ids repetidos
bool Cliente::existeID(int id) {
	vector<Cliente> lista = cargarLista();
	
	for (int i = 0; i < lista.size(); i++) {
		if (lista[i].GetID() == id) {
			return true;
		}
	}
	
	return false;
}

// modificar email y telefono de un cliente
bool Cliente::modificarCliente(int idActual, string nuevoNombre, string nuevoEmail, string nuevoTelefono){
	//carga lista de clientes
	vector<Cliente> lista = cargarLista();
	bool encontrado = false;
	
	for (int i = 0; i < lista.size(); i++) {
		//busca por id y setea los valores nuevos
		if (lista[i].GetID() == idActual) {
			lista[i].setNombre(nuevoNombre);
			lista[i].setEmail(nuevoEmail);
			lista[i].setTelefono(nuevoTelefono);
			//si los encuentra y los cambia, define un true
			encontrado = true;
			break;
		}
	}
	
	if (!encontrado) {//si no lo encuentra, retorna false
		return false;
	}
	
	// reescribimos todo el archivo
	ofstream archivo("Clientes.dat", ios::binary | ios::trunc);//bandera trunc: borra el contenido anterior del archivo para escribir
	
	if (!archivo.is_open()) {
		return false;
	}
	
	int largo;
	//carga el archivo con la lista ya modificada
	for (int i = 0; i < lista.size(); i++) {
		
		int id = lista[i].GetID();
		string nombre = lista[i].getNombre();
		string email = lista[i].getEmail();
		string telefono = lista[i].getTelefono();
		
		archivo.write((char*)&id, sizeof(int));
		
		largo = nombre.size();
		archivo.write((char*)&largo, sizeof(int));
		archivo.write(nombre.c_str(), largo);
		
		largo = email.size();
		archivo.write((char*)&largo, sizeof(int));
		archivo.write(email.c_str(), largo);
		
		largo = telefono.size();
		archivo.write((char*)&largo, sizeof(int));
		archivo.write(telefono.c_str(), largo);
	}
	
	archivo.close();
	return true;
}
