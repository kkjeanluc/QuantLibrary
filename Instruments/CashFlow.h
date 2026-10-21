#pragma once
#include "Core/Date.h"

namespace Quant
{
    struct CashFlow
    {
        Date accrualStartDate;
        Date accrualEndDate;
        Date paymentDate;
        double couponRate;
        double couponAmount;
    };
}