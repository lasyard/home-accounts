#ifndef _HA_DATA_YEARS_PANEL_H_
#define _HA_DATA_YEARS_PANEL_H_

#include "../HaGridPanel.h"
#include "../WxUtils.h"

#include "YearsGrid.h"

class YearsPanel : public HaGridPanel<YearsTable, YearsDoc, YearsGrid, true>
{
    DECLARE_DYNAMIC_CLASS(YearsPanel)
    DECLARE_EVENT_TABLE()

public:
    DECLARE_TM(YearsPanel)

    YearsPanel(wxWindow *parent = nullptr);
    virtual ~YearsPanel();

    const std::string GetSectionName() const override;
};

#endif /* _HA_DATA_YEARS_PANEL_H_ */
