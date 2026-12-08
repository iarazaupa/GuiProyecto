#ifndef ESTILOS_UI_H
#define ESTILOS_UI_H

#include <wx/wx.h>
#include <wx/grid.h>
#include <vector>

namespace EstilosUI {

// Paleta minimalista clara (Slate neutro + acento cobalto)
inline wxColour BgVentana()        { return wxColour(248, 250, 252); } // #F8FAFC
inline wxColour BgSuperficie()     { return wxColour(255, 255, 255); } // #FFFFFF
inline wxColour BgSecundario()     { return wxColour(241, 245, 249); } // #F1F5F9
inline wxColour BgSecundarioHover(){ return wxColour(226, 232, 240); } // #E2E8F0
inline wxColour BgFilaAlterna()    { return wxColour(248, 250, 252); } // #F8FAFC
inline wxColour Borde()            { return wxColour(226, 232, 240); } // #E2E8F0
inline wxColour TextoPrincipal()   { return wxColour(15, 23, 42); }    // #0F172A
inline wxColour TextoSecundario()  { return wxColour(100, 116, 139); } // #64748B
inline wxColour Acento()           { return wxColour(37, 99, 235); }   // #2563EB
inline wxColour AcentoHover()      { return wxColour(29, 78, 216); }   // #1D4ED8
inline wxColour Exito()            { return wxColour(22, 163, 74); }   // #16A34A
inline wxColour ExitoHover()       { return wxColour(21, 128, 61); }   // #15803D
inline wxColour Peligro()          { return wxColour(220, 38, 38); }   // #DC2626
inline wxColour PeligroHover()     { return wxColour(185, 28, 28); }   // #B91C1C
inline wxColour PeligroSuaveBg()   { return wxColour(254, 242, 242); } // #FEF2F2
inline wxColour PeligroSuaveHov()  { return wxColour(254, 226, 226); } // #FEE2E2
inline wxColour AlertaBg()         { return wxColour(254, 243, 199); } // #FEF3C7
inline wxColour AlertaTexto()      { return wxColour(180, 83, 9); }    // #B45309
inline wxColour SeleccionBg()      { return wxColour(219, 234, 254); } // #DBEAFE

// Tipografia unificada
wxFont FuenteTitulo();
wxFont FuenteSubtitulo();
wxFont FuenteCuerpo();
wxFont FuenteCuerpoNegrita();
wxFont FuentePequenia();
wxFont FuenteTablaHeader();

// Helpers de estilizado
void AplicarTemaVentana(wxWindow* win, const wxString& titulo = wxEmptyString);
void EstilizarCard(wxWindow* panel);
void EstilizarTitulo(wxStaticText* lbl);
void EstilizarSubtitulo(wxStaticText* lbl);
void EstilizarEtiqueta(wxStaticText* lbl, bool secundaria = false, bool negrita = false);

void EstilizarBotonPrimario(wxButton* btn, int anchoMin = 130);
void EstilizarBotonExito(wxButton* btn, int anchoMin = 140);
void EstilizarBotonPeligro(wxButton* btn, int anchoMin = 120, bool rellenoSolido = false);
void EstilizarBotonSecundario(wxButton* btn, int anchoMin = 120);
void EstilizarBotonSutil(wxButton* btn, int anchoMin = 100);

void EstilizarCampo(wxTextCtrl* txt, const wxString& placeholder = wxEmptyString, int anchoMin = 200);
void EstilizarCombo(wxComboBox* cmb, int anchoMin = 200);

void EstilizarTabla(wxGrid* grid, bool soloLectura = true);
void AjustarTabla(wxGrid* grid,
                  const std::vector<int>& colsDerecha = {},
                  int colAlertaStock = -1,
                  int umbralAlerta = 5);

} // namespace EstilosUI

#endif
