#ifndef SISTEMA_H
#define SISTEMA_H

#include <string>
#include <vector>
#include <functional>
#include "Cliente.h"
#include "Producto.h"
#include "Venta.h"
#include "Stock.h"

using namespace std;

class Sistema {
	
private:
	
	vector<Producto> m_listaProductos;
	struct ObservadorCategorias {
		int id;
		function<void()> callback;
	};
	vector<ObservadorCategorias> m_observadoresCategorias;
	int m_siguienteIdObservador = 1;
	void NotificarCambioCategorias();
	Cliente m_gestor;
	Producto m_gestorProducto;
	Venta m_venta;
	Stock m_stock;
	
public:
	Sistema();
	
	bool existePasswordAdmin();
	bool crearPasswordAdmin(const string& password, int pregunta1, const string& respuesta1, int pregunta2, const string& respuesta2);
	bool verificarPassword(const string& password);
	bool obtenerPreguntasConfiguradas(int& pregunta1, int& pregunta2);
	bool verificarRespuestasSeguridad(const string& respuesta1, const string& respuesta2);
	bool actualizarPasswordAdmin(const string& nuevaPassword);
	static vector<string> ObtenerPreguntasSeguridad();
	
	///Haciendo los metodos del menu normal///
	bool agregarCliente(int id, string nombre, string email, string telefono);
	Cliente BuscarCliente(int Dni);
	bool ListarClientes(vector<Cliente> &clientes);
	bool ListarProductos(vector<Producto> &productos);
	
	vector<string> ObtenerCategorias();
	// Suscripcionn para refrescar vistas cuando cambian productos o categorías
	int SuscribirCambioCategorias(const function<void()>& callback);
	void DesuscribirCambioCategorias(int idObservador);
	Producto* BuscarProducto(int idProducto);
	bool CantidadValida(int cantidad);
	int ObtenerCantidadProductoEnVenta(Venta& venta,int idProducto);
	bool HayStockDisponible(Venta& venta,Producto* producto,int cantidad);
	bool AgregarProductoAVenta(Venta& venta,Producto* producto,int cantidad);
	bool QuitarProductoDeVenta(Venta& venta,int idProducto,int cantidad);
	bool ConfirmarVenta(Venta& venta);
	void ActualizarProductos();
	bool ModificarCliente(int dni, string nombre, string email, string telefono);
	bool verificarDniVenta(int dni);
	bool AgregarProductoAdmin(int id, int stock, string nombre, string categoria, double precio);
	bool QuitarProductoAdmin(int idProducto);
	vector<Venta> VerVentas();
	bool cantidadVentasMes(int contadorMeses[], double totalDineroMeses[]);
	vector<Producto> StockBajo();
	int EliminarCategoria(string categoria);
	bool BuscarProducto(int id, Producto &producto);
	bool EditarProducto(Producto &producto);
};

#endif






