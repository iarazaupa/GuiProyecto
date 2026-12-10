///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/statbmp.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/string.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/button.h>
#include <wx/frame.h>
#include <wx/textctrl.h>
#include <wx/grid.h>
#include <wx/combobox.h>
#include <wx/dialog.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class BasePrincipal
///////////////////////////////////////////////////////////////////////////////
class BasePrincipal : public wxFrame
{
	private:

	protected:
		wxStaticBitmap* m_bitmap1;
		wxStaticText* m_staticText2;
		wxButton* m_venta;
		wxButton* m_admin;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonVendedor( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonAdministrador( wxCommandEvent& event ) { event.Skip(); }


	public:

		BasePrincipal( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Ventas y Stock — Inicio"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 960,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BasePrincipal();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseMenuPrincipalVend
///////////////////////////////////////////////////////////////////////////////
class BaseMenuPrincipalVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText2;
		wxButton* m_BotonAggClienteVend;
		wxButton* m_BotonVenderVend;
		wxButton* m_BotonVerstockVend;
		wxButton* m_botonModfDatosClientes;
		wxTextCtrl* m_TextoMenuPVend;
		wxGrid* m_TablaClientesVend;
		wxButton* m_BotonVolverVend;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonAggClienteVend( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVenderVend( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonStockVend( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonModifClienteVend( wxCommandEvent& event ) { event.Skip(); }
		virtual void FiltrarClientes( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickEnFila( wxGridEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolverVend( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseMenuPrincipalVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Panel Principal"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 940,560 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseMenuPrincipalVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseStockVend
///////////////////////////////////////////////////////////////////////////////
class BaseStockVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText3;
		wxGrid* m_TablaStockVend;
		wxButton* m_BotonVolverStockVend;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonVolverStockVend( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseStockVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Stock de Productos"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 780,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseStockVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseAggClienteVend
///////////////////////////////////////////////////////////////////////////////
class BaseAggClienteVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText4;
		wxStaticText* m_staticText5;
		wxTextCtrl* m_textDNIAggClienteVend;
		wxStaticText* m_staticText6;
		wxTextCtrl* m_textNomAggClienteVend;
		wxStaticText* m_staticText7;
		wxTextCtrl* m_textEmailAggClienteVend;
		wxStaticText* m_staticText8;
		wxTextCtrl* m_textTelAggClienteVend;
		wxButton* m_BotonAgregarAggClienteVend;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBtnAggClienteVend( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseAggClienteVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Agregar Cliente"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 460,390 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseAggClienteVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseVentaVend
///////////////////////////////////////////////////////////////////////////////
class BaseVentaVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText9;
		wxStaticText* m_staticText10;
		wxTextCtrl* m_TextoVentaVend;
		wxButton* m_BotonBuscarVentaVend;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonBuscar( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseVentaVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Iniciar Venta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 460,240 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseVentaVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseMenuVentaVend
///////////////////////////////////////////////////////////////////////////////
class BaseMenuVentaVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText11;
		wxStaticText* m_staticText92;
		wxStaticText* m_nombreCliente;
		wxButton* m_BotonAggProductoMenuVentaVend;
		wxButton* m_BotonQuitProductoMenuVentaVend;
		wxButton* m_BotonTicketMenuVentaVend;
		wxStaticText* m_staticTextResumen;
		wxGrid* m_GridTicketResumen;
		wxStaticText* m_textTotalResumen;
		wxButton* m_BotonConfVentaMenuVentaVend;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonAggProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonQuitProductoMenuVentaVendOnButtonClick( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonTicket( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonConfirmarVenta( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseMenuVentaVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Menú de Venta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 860,520 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseMenuVentaVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseMVAggProductoVend
///////////////////////////////////////////////////////////////////////////////
class BaseMVAggProductoVend : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText12;
		wxStaticText* m_staticText13;
		wxComboBox* m_categoria;
		wxStaticText* m_staticText131;
		wxTextCtrl* m_IDProdVend1;
		wxStaticText* m_staticText14;
		wxTextCtrl* m_CantidadVend;
		wxGrid* m_TablaAggProductoVend;
		wxButton* m_BotonAggProductoVend;
		wxButton* m_BotonVolverVend;

		// Virtual event handlers, override them in your derived class
		virtual void BuscarPorCategoria( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickEnCelda( wxGridEvent& event ) { event.Skip(); }
		virtual void ClickBotonAggProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolverVend( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseMVAggProductoVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Venta — Agregar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 760,540 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseMVAggProductoVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseMVQuitarProd
///////////////////////////////////////////////////////////////////////////////
class BaseMVQuitarProd : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText15;
		wxStaticText* m_staticText16;
		wxTextCtrl* m_textIDQuitarProdVend;
		wxStaticText* m_staticText19;
		wxTextCtrl* m_textCantQuitarProdVend;
		wxGrid* m_TablaQuitarProdVend;
		wxButton* m_BotonEliminarQuitProdVend;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickEnCelda( wxGridEvent& event ) { event.Skip(); }
		virtual void ClickBotonEliminar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseMVQuitarProd( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Venta — Quitar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 680,480 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseMVQuitarProd();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseTicketActual
///////////////////////////////////////////////////////////////////////////////
class BaseTicketActual : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText20;
		wxStaticText* m_staticText21;
		wxStaticText* m_textVentaID;
		wxStaticText* m_staticText23;
		wxStaticText* m_textCliente;
		wxStaticText* m_staticText25;
		wxStaticText* m_textProducto;
		wxStaticText* m_staticText27;
		wxStaticText* m_textCantidad;
		wxStaticText* m_staticText29;
		wxStaticText* m_textPrecioUnitario;
		wxStaticText* m_staticText31;
		wxStaticText* m_textSubtotal;
		wxStaticText* m_staticText33;
		wxStaticText* m_textFecha;
		wxStaticText* m_staticText35;
		wxStaticText* m_textTotal;

	public:

		BaseTicketActual( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Ticket Actual"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 440,460 ), long style = wxDEFAULT_DIALOG_STYLE );

		~BaseTicketActual();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseVentaConfirmadaVend
///////////////////////////////////////////////////////////////////////////////
class BaseVentaConfirmadaVend : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText20;
		wxStaticText* m_staticText21;
		wxStaticText* m_textVentaConfID;
		wxStaticText* m_staticText23;
		wxStaticText* m_textClienteConf;
		wxStaticText* m_staticText25;
		wxStaticText* m_textProductoConf;
		wxStaticText* m_staticText27;
		wxStaticText* m_textCantidadConf;
		wxStaticText* m_staticText29;
		wxStaticText* m_textPrecioUnitarioConf;
		wxStaticText* m_staticText31;
		wxStaticText* m_textSubtotalConf;
		wxStaticText* m_staticText33;
		wxStaticText* m_textFechaConf;
		wxStaticText* m_staticText35;
		wxStaticText* m_textTotalConf;
		wxButton* m_MenuPrincipalVConf;

	public:

		BaseVentaConfirmadaVend( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Ticket Confirmado"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 440,500 ), long style = wxDEFAULT_DIALOG_STYLE );

		~BaseVentaConfirmadaVend();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseBuscarClienteResult
///////////////////////////////////////////////////////////////////////////////
class BaseBuscarClienteResult : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText88;
		wxStaticText* m_staticText89;
		wxStaticText* m_TextDniCliente;
		wxStaticText* m_staticText90;
		wxStaticText* m_textNombreCliente;
		wxStaticText* m_staticText91;
		wxStaticText* m_textEmailCliente;
		wxStaticText* m_staticText92;
		wxStaticText* m_textTelefonoCliente;

	public:

		BaseBuscarClienteResult( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Detalle del Cliente"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 380,320 ), long style = wxDEFAULT_DIALOG_STYLE );

		~BaseBuscarClienteResult();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseModificarCliente
///////////////////////////////////////////////////////////////////////////////
class BaseModificarCliente : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText88;
		wxStaticText* m_staticText89;
		wxStaticText* m_TextDniCliente;
		wxStaticText* m_staticText126;
		wxTextCtrl* m_TextModifNombreCliente;
		wxStaticText* m_staticText1261;
		wxTextCtrl* m_TextModifEmailCliente;
		wxStaticText* m_staticText1262;
		wxTextCtrl* m_TextModifTelefonoCliente;
		wxButton* m_BotonGuardarModificacion;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonModificarCliente( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseModificarCliente( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Vendedor — Modificar Cliente"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 480,410 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseModificarCliente();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseAdministradorContrasenia
///////////////////////////////////////////////////////////////////////////////
class BaseAdministradorContrasenia : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText74;
		wxTextCtrl* m_textIngreseContraseniaAdmin;
		wxButton* m_botonIngresarAdmin;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonIngresar( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseAdministradorContrasenia( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Acceso Administrador"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 380,230 ), long style = wxDEFAULT_DIALOG_STYLE );

		~BaseAdministradorContrasenia();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseMenuAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseMenuAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText75;
		wxStaticText* m_staticText76;
		wxGrid* m_gridVentasDelMes;
		wxStaticText* m_staticText77;
		wxGrid* m_gridProductoStockBajo;
		wxButton* m_BotonAggClienteAdmin;
		wxButton* m_BotonVerListClienteAdmin;
		wxButton* m_BotonQuitarProdAdmin;
		wxButton* m_BotonVerVentasAdmin;
		wxButton* m_BotonAggProdAdmin;
		wxButton* m_BotonVerListProdAdmin;
		wxButton* m_BotonEditarProductoAdmin;
		wxButton* m_BotonMenuPrincipalAdmin;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonAgregarCliente( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVerListaClientes( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonQuitarProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVerVentas( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonAggProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonListaProductos( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonEditarProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBtnMenuPrin( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseMenuAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Panel de Control"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 940,580 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseMenuAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseAggClienteAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseAggClienteAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText4;
		wxStaticText* m_staticText5;
		wxTextCtrl* m_textDNIAggClienteVend;
		wxStaticText* m_staticText6;
		wxTextCtrl* m_textNomAggClienteAdmin;
		wxStaticText* m_staticText7;
		wxTextCtrl* m_textEmailAggClienteVend;
		wxStaticText* m_staticText8;
		wxTextCtrl* m_textTelAggClienteAdmin;
		wxButton* m_BotonAgregarAggClienteAdmin;
		wxButton* m_buttonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBtnAggClienteAdmin( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseAggClienteAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Agregar Cliente"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 460,390 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseAggClienteAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseAggProductoAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseAggProductoAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText84;
		wxComboBox* m_BoxCategorias;
		wxStaticText* m_staticText5;
		wxTextCtrl* m_TextIDProducAdmin;
		wxStaticText* m_staticText6;
		wxTextCtrl* m_TextNombreAdmin;
		wxStaticText* m_staticText7;
		wxTextCtrl* m_TextoPrecioAdmin;
		wxStaticText* m_staticText8;
		wxTextCtrl* m_TextStockAdmin;
		wxButton* m_BotonAggAdmin;
		wxButton* m_buttonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonAgg( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickVovler( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseAggProductoAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Agregar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 480,440 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseAggProductoAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseQuitarProductoAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseQuitarProductoAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText88;
		wxGrid* m_GridQuitarProducAdmin;
		wxButton* m_BotonEliminarAdmin;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickEnCelda( wxGridEvent& event ) { event.Skip(); }
		virtual void ClickBotonEliminar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseQuitarProductoAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Eliminar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 620,480 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseQuitarProductoAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseListProdAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseListProdAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText89;
		wxGrid* m_GridListProdAdmin;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseListProdAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Lista de Productos"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 780,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseListProdAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseVentasAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseVentasAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText90;
		wxGrid* m_GridVentasAdmin;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseVentasAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Historial de Ventas"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 780,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseVentasAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseListClienteAdmin
///////////////////////////////////////////////////////////////////////////////
class BaseListClienteAdmin : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText91;
		wxGrid* m_GridListClienteAdmin;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseListClienteAdmin( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Lista de Clientes"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 720,480 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseListClienteAdmin();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BaseEditarProducto
///////////////////////////////////////////////////////////////////////////////
class BaseEditarProducto : public wxFrame
{
	private:

	protected:
		wxStaticText* m_staticText92;
		wxGrid* m_TablaAggProductoAdmin;
		wxStaticText* m_staticText93;
		wxTextCtrl* m_TextNomAdmin;
		wxStaticText* m_staticText97;
		wxComboBox* m_BoxCategoriaAdmin;
		wxStaticText* m_staticText98;
		wxTextCtrl* m_TextPrecioAdmin;
		wxStaticText* m_staticText99;
		wxTextCtrl* m_TextStockAdmin;
		wxButton* m_BotonGuardarAdmin;
		wxButton* m_BotonVolver;

		// Virtual event handlers, override them in your derived class
		virtual void ClickEnFila( wxGridEvent& event ) { event.Skip(); }
		virtual void ClickBotonGuardar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonVolver( wxCommandEvent& event ) { event.Skip(); }


	public:

		BaseEditarProducto( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Administrador — Editar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 800,540 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~BaseEditarProducto();

};

