#ifndef HIJALISTPRODADMIN_H
#define HIJALISTPRODADMIN_H
#include "wxfb_project.h"
#include "Sistema.h"

class HijaListProdAdmin : public BaseListProdAdmin {
	
private:
	Sistema *m_sistema;
	wxWindow *m_padre;
protected:
	void AlCerrar(wxCloseEvent& event);
public:
	HijaListProdAdmin(wxWindow *parent, Sistema *sistema);
	~HijaListProdAdmin();
};

#endif

