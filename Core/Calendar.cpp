#include "Calendar.h"
#include "Weekdays.h"
#include<stdexcept>
namespace Quant 
{
 bool Calendar::isBusinessDay( const Date& date) const 
 {
	 return !isWeekend(date) && !isHoliday(date);
 }
 bool Calendar::isWeekend(const Date& date) const
 {

	 return (date.weekday() == Weekday::Saturday || date.weekday() == Weekday::Sunday);
 }
 
 Date Calendar::adjust(
     const Date& date,
     BusinessDayConvention convention) const
 {
     switch (convention)
     {
     case BusinessDayConvention::Following:
         for (int i = 0; i <= 366; ++i)
         {
             Date dateAdj = date + i;
             if (isBusinessDay(dateAdj))
                 return dateAdj;
         }
         break;

     case BusinessDayConvention::Preceding:
         for (int i = 0; i <= 366; ++i)
         {
             Date dateAdj = date - i;
             if (isBusinessDay(dateAdj))
                 return dateAdj;
         }
         break;

     case BusinessDayConvention::ModifiedFollowing:
     {
         // On avance jusqu'au prochain jour ouvré.
         for (int i = 0; i <= 366; ++i)
         {
             Date dateAdj = date + i;

             if (isBusinessDay(dateAdj))
             {
                 // Si le mois change, on revient en arrière.
                 if (dateAdj.month() != date.month() ||
                     dateAdj.year() != date.year())
                 {
                     return adjust(
                         date,
                         BusinessDayConvention::Preceding
                     );
                 }

                 return dateAdj;
             }
         }
         break;
     }

     case BusinessDayConvention::ModifiedPreceding:
     {
         // On recule jusqu'au précédent jour ouvré.
         for (int i = 0; i <= 366; ++i)
         {
             Date dateAdj = date - i;

             if (isBusinessDay(dateAdj))
             {
                 // Si le mois change, on avance.
                 if (dateAdj.month() != date.month() ||
                     dateAdj.year() != date.year())
                 {
                     return adjust(
                         date,
                         BusinessDayConvention::Following
                     );
                 }

                 return dateAdj;
             }
         }
         break;
     }

     case BusinessDayConvention::Unadjusted:
         return date;
     }

     throw std::runtime_error(
         "Unable to adjust date within search limit"
     );
 }

}