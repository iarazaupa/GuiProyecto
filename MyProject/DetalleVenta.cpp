#include "DetalleVenta.h"

//constructor recibe un puntero a un producto y una cantidad
DetalleVenta::DetalleVenta (Producto * producto, int cantidad) {
	if (producto != nullptr) { //verif que no sea nulo
		m_producto = *producto;//copia el  producto recibido en el atributo
		m_valido = true; //verifica que el detalle tiene producto valido
	} else {
		m_valido = false;
	}
	m_cantidad = cantidad;// guarda la cantidad de unidades del producto en una variable privada
}
// devuelve un puntero al producto si el detalle es valido
Producto* DetalleVenta::GetProducto ( ) {
	if(m_valido == true){
		return &m_producto;	// si m_valido es true, devuelve la direccion del Producto
	}else{
		return nullptr;	//si es false, devuelve un puntero nulo
	}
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
//modifica la cantidad de productos ya agregados al ticket actual 
bool DetalleVenta::DisminuirCantidad(int cantidad) {// recibe una cantidad a quitar
	if (cantidad <= m_cantidad) {//compara si esa cantidad es menor o igual a lo que ya agregue a mi ticket actual
		m_cantidad -= cantidad; //luego la disminuye
		return true;// devuelve true si se quito
	}
	
	return false;//devulve false si la cantidad no era menor a la que ya estaba agregada
}
// setters- metodos de escritura
void DetalleVenta::SetCantidad (int cantidad) {
	m_cantidad = cantidad;
}


