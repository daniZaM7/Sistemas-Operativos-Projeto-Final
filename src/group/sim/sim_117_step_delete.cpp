/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
 *  \author: 108467 - Marta Cristina Ferreira Coutinho de Almeida (marta.almeida03 at ua dot pt)
 *  \date: December, 2025
*/

#include "somm25nm.h"

namespace group
{
    void simStepDelete(uint16_t pid)
    {
        // Delete process from PCT
        pctDelete(pid);
    }
} // end of namespace group

