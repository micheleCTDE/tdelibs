#ifndef _TDEGLOBALACCEL_EMB_H
#define _TDEGLOBALACCEL_EMB_H

#include "tdeaccelbase.h"
#include "tdeshortcut.h"

class TDEGlobalAccelPrivate
{
public:
	TDEGlobalAccelPrivate();

	virtual void setEnabled( bool bEnabled );

	virtual bool connectKey( TDEAccelAction&, KKeySequence );
	virtual bool disconnectKey( TDEAccelAction&, KKeySequence );
};

#endif // _TDEGLOBALACCEL_EMB_H
