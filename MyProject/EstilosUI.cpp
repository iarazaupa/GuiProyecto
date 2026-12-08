#include "EstilosUI.h"

namespace EstilosUI {

namespace {

void ConfigurarBotonPlano(wxButton* btn,
                          const wxColour& bgNormal,
                          const wxColour& bgHover,
                          const wxColour& fg,
                          const wxFont& font,
                          int anchoMin)
{
	if (!btn) return;
	btn->SetWindowStyleFlag((btn->GetWindowStyleFlag() & ~wxBORDER_MASK) | wxBORDER_NONE);
	btn->SetBackgroundColour(bgNormal);
	btn->SetForegroundColour(fg);
	btn->SetFont(font);
	btn->SetMinSize(wxSize(anchoMin, 34));
	btn->SetCursor(wxCursor(wxCURSOR_HAND));

	btn->Bind(wxEVT_ENTER_WINDOW, [btn, bgHover](wxMouseEvent& event) {
		if (btn->IsEnabled()) {
			btn->SetBackgroundColour(bgHover);
			btn->Refresh();
		}
		event.Skip();
	});
	btn->Bind(wxEVT_LEAVE_WINDOW, [btn, bgNormal](wxMouseEvent& event) {
		btn->SetBackgroundColour(bgNormal);
		btn->Refresh();
		event.Skip();
	});
}

} // namespace

wxFont FuenteTitulo() {
	return wxFont(16, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Segoe UI"));
}

wxFont FuenteSubtitulo() {
	return wxFont(11, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Segoe UI"));
}

wxFont FuenteCuerpo() {
	return wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Segoe UI"));
}

wxFont FuenteCuerpoNegrita() {
	return wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Segoe UI"));
}

wxFont FuentePequenia() {
	return wxFont(9, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Segoe UI"));
}

wxFont FuenteTablaHeader() {
	return wxFont(9, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Segoe UI"));
}

void AplicarTemaVentana(wxWindow* win, const wxString& titulo) {
	if (!win) return;
	win->SetBackgroundColour(BgVentana());
	win->SetForegroundColour(TextoPrincipal());
	win->SetFont(FuenteCuerpo());

	if (!titulo.IsEmpty()) {
		if (wxTopLevelWindow* tlw = dynamic_cast<wxTopLevelWindow*>(win)) {
			tlw->SetTitle(titulo);
		}
	}
}

void EstilizarCard(wxWindow* panel) {
	if (!panel) return;
	panel->SetBackgroundColour(BgSuperficie());
	panel->SetForegroundColour(TextoPrincipal());
	panel->SetFont(FuenteCuerpo());
}

void EstilizarTitulo(wxStaticText* lbl) {
	if (!lbl) return;
	lbl->SetFont(FuenteTitulo());
	lbl->SetForegroundColour(TextoPrincipal());
	lbl->SetBackgroundColour(lbl->GetParent() ? lbl->GetParent()->GetBackgroundColour() : BgVentana());
}

void EstilizarSubtitulo(wxStaticText* lbl) {
	if (!lbl) return;
	lbl->SetFont(FuenteSubtitulo());
	lbl->SetForegroundColour(TextoPrincipal());
	lbl->SetBackgroundColour(lbl->GetParent() ? lbl->GetParent()->GetBackgroundColour() : BgVentana());
}

void EstilizarEtiqueta(wxStaticText* lbl, bool secundaria, bool negrita) {
	if (!lbl) return;
	lbl->SetFont(negrita ? FuenteCuerpoNegrita() : FuenteCuerpo());
	lbl->SetForegroundColour(secundaria ? TextoSecundario() : TextoPrincipal());
	lbl->SetBackgroundColour(lbl->GetParent() ? lbl->GetParent()->GetBackgroundColour() : BgVentana());
}

void EstilizarBotonPrimario(wxButton* btn, int anchoMin) {
	ConfigurarBotonPlano(btn, Acento(), AcentoHover(), wxColour(255, 255, 255), FuenteCuerpoNegrita(), anchoMin);
}

void EstilizarBotonExito(wxButton* btn, int anchoMin) {
	ConfigurarBotonPlano(btn, Exito(), ExitoHover(), wxColour(255, 255, 255), FuenteCuerpoNegrita(), anchoMin);
}

void EstilizarBotonPeligro(wxButton* btn, int anchoMin, bool rellenoSolido) {
	if (rellenoSolido) {
		ConfigurarBotonPlano(btn, Peligro(), PeligroHover(), wxColour(255, 255, 255), FuenteCuerpoNegrita(), anchoMin);
	} else {
		ConfigurarBotonPlano(btn, PeligroSuaveBg(), PeligroSuaveHov(), Peligro(), FuenteCuerpoNegrita(), anchoMin);
	}
}

void EstilizarBotonSecundario(wxButton* btn, int anchoMin) {
	ConfigurarBotonPlano(btn, BgSecundario(), BgSecundarioHover(), TextoPrincipal(), FuenteCuerpo(), anchoMin);
}

void EstilizarBotonSutil(wxButton* btn, int anchoMin) {
	ConfigurarBotonPlano(btn, BgVentana(), BgSecundario(), TextoSecundario(), FuenteCuerpo(), anchoMin);
}

void EstilizarCampo(wxTextCtrl* txt, const wxString& placeholder, int anchoMin) {
	if (!txt) return;
	txt->SetBackgroundColour(BgSuperficie());
	txt->SetForegroundColour(TextoPrincipal());
	txt->SetFont(FuenteCuerpo());
	txt->SetMinSize(wxSize(anchoMin, 30));
	if (!placeholder.IsEmpty()) {
		txt->SetHint(placeholder);
	}
}

void EstilizarCombo(wxComboBox* cmb, int anchoMin) {
	if (!cmb) return;
	cmb->SetBackgroundColour(BgSuperficie());
	cmb->SetForegroundColour(TextoPrincipal());
	cmb->SetFont(FuenteCuerpo());
	cmb->SetMinSize(wxSize(anchoMin, 30));
}

void EstilizarTabla(wxGrid* grid, bool soloLectura) {
	if (!grid) return;
	grid->EnableEditing(!soloLectura);
	grid->SetSelectionMode(wxGrid::wxGridSelectRows);
	grid->EnableGridLines(true);
	grid->SetGridLineColour(Borde());
	grid->EnableDragGridSize(false);
	grid->EnableDragRowSize(false);
	grid->EnableDragColMove(false);
	grid->SetRowLabelSize(0);
	grid->SetColLabelSize(32);
	grid->SetDefaultRowSize(28, true);

	grid->SetLabelBackgroundColour(BgSecundario());
	grid->SetLabelTextColour(TextoSecundario());
	grid->SetLabelFont(FuenteTablaHeader());
	grid->SetColLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);

	grid->SetDefaultCellBackgroundColour(BgSuperficie());
	grid->SetDefaultCellTextColour(TextoPrincipal());
	grid->SetDefaultCellFont(FuenteCuerpo());
	grid->SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_CENTER);

	grid->SetSelectionBackground(SeleccionBg());
	grid->SetSelectionForeground(TextoPrincipal());
}

void AjustarTabla(wxGrid* grid,
                  const std::vector<int>& colsDerecha,
                  int colAlertaStock,
                  int umbralAlerta)
{
	if (!grid) return;

	const int rows = grid->GetNumberRows();
	const int cols = grid->GetNumberCols();

	for (int r = 0; r < rows; ++r) {
		const wxColour rowBg = (r % 2 == 0) ? BgSuperficie() : BgFilaAlterna();
		for (int c = 0; c < cols; ++c) {
			grid->SetCellBackgroundColour(r, c, rowBg);
			grid->SetCellTextColour(r, c, TextoPrincipal());
			grid->SetCellFont(r, c, FuenteCuerpo());
			grid->SetCellAlignment(r, c, wxALIGN_LEFT, wxALIGN_CENTER);
		}
		for (int colDer : colsDerecha) {
			if (colDer >= 0 && colDer < cols) {
				grid->SetCellAlignment(r, colDer, wxALIGN_RIGHT, wxALIGN_CENTER);
			}
		}
		if (colAlertaStock >= 0 && colAlertaStock < cols) {
			long stockVal = 0;
			if (grid->GetCellValue(r, colAlertaStock).ToLong(&stockVal) && stockVal <= umbralAlerta) {
				grid->SetCellBackgroundColour(r, colAlertaStock, AlertaBg());
				grid->SetCellTextColour(r, colAlertaStock, AlertaTexto());
				grid->SetCellFont(r, colAlertaStock, FuenteCuerpoNegrita());
			}
		}
	}

	grid->AutoSizeColumns(false);
	for (int c = 0; c < cols; ++c) {
		int w = grid->GetColSize(c);
		if (w < 68) w = 68;
		grid->SetColSize(c, w + 22);
	}
	grid->ForceRefresh();
}

} // namespace EstilosUI
