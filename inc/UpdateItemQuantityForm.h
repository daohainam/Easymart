
#ifndef _UPDATEITEMQUANTITYFORM_H_
#define _UPDATEITEMQUANTITYFORM_H_

#include <FBase.h>
#include <FUi.h>
#include "AppRequests.h"
#include "EasyMartBaseForm.h"
#include "Rating.h"
#include "ServiceManager.h"

class UpdateItemQuantityForm :
	public AppRequests,
	public IActionEventListener,
	public EasyMartBaseForm
{
	Rating* _pRating;

	void updateRemoveNoteVisibility(bool visible)
	{
		Label* pRemoveNote = static_cast<Label *>(GetControl(L"IDC_REMOVE_NOTE_LABEL", true));
		pRemoveNote->SetShowState(visible);
		//pRemoveNote->Draw();
		//pRemoveNote->Show();

		Draw();
		Show();
	}
// Construction
public:
	UpdateItemQuantityForm(void);
	virtual ~UpdateItemQuantityForm(void);
	bool Initialize();
	result OnInitializing(void);
	result OnTerminating(void);

	virtual result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);

	// Implementation
protected:

// Generated call-back functions
public:
	static const int ID_GO_BACK = 101;
	static const int ID_UPDATE_QUANTITY = 102;
	static const int ID_INC_1_QUANTITY = 103;
	static const int ID_DEC_1_QUANTITY = 104;

};

#endif
