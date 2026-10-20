#pragma once
#include "Core/Date.h"

namespace Quant
{
    struct CashFlow
    {
        Date accrualStartDate;
        Date accrualEndDate;
        Date paymentDate;
        double amount;

        CashFlow(Date accrualStartDate,
            Date accrualEndDate,
            Date paymentDate,
            double amount);
    };
}