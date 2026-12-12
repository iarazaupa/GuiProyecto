#include "DetalleVenta.h"

//constructor recibe un puntero a un producto y una cantidad
DetalleVenta::DetalleVenta (Producto * producto, int cantidad) {
	if (producto != nullptr) { //verif que no sea nulo y copia el  producto recibido en el atributo
		m_producto = *producto;
		m_valido = true; //verifica que el detalle tiene producto valido
	} else {
		m_valido = false;
	}
	m_cantidad = cantidad;// guarda la cantidad de unidades del producto en una variable privada
}
// devuelve un puntero al producto si el detalle es valido
Producto* DetalleVenta::GetProducto ( ) {
	return m_valido ? &m_producto : nullptr;
	// si m_valido es true, devuelve la direccion del Producto
	//si es false, devuelve un puntero nulo
}
//devuelve cantidad de unidades del producto
int DetalleVenta::GetCantidad ( ) {
	return m_cantidad;
}
//calcula y devuelve el subtotal del detalle de la venta
double DetalleVenta::CalcularSubtotal () {
	if (!m_valido)//comprueba si el detalle no tiene un producto valido, sino es valido devuelve cero
		return 0.0;
	return m_producto.GetPrecio() * m_cantidad; // si es valido multiplica el precio por la cantidad de unidades
}

bool DetalleVenta::DisminuirCantidad(int cantidad) {
	if (cantidad <= m_cantidad) {
		m_cantidad -= cantidad;
		return true;
	}
	
	return false;
}

void DetalleVenta::SetCantidad (int cantidad) {
	m_cantidad = cantidad;
}


