/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)  
 *  \date: December, 2025
*/


#include "somm25nm.h"

namespace group
{
    void simRun(uint32_t cnt, bool blocking)
    {
        if (cnt == 0)
        {
            while (simStep(blocking))
            {

            }
        }
        else
        {
            uint32_t steps = 0;
            for (; steps < cnt; steps++)
            {
                if (!simStep(blocking))
                {
                    break;
                }
            }
        }
    }
} // end of namespace group

