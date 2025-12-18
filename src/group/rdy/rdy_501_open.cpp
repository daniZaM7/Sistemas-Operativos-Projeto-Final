/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */

#include "rdy.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    void rdyOpen(RdySchedulingPolicy policy)
    {

        // If POLICY is not the correct one, sends Exception
        // THis is not defined in the rdy.cpp of the teacher like other cases
        if(policy != SPN && policy != HRRN && policy != SRT){
            throw Exception(ENOSYS, __func__);
        }

        rdyHead = nullptr; // READY Queue inicializada como vazia

        rdyPolicy = policy; // Iniciar READY POLICY com a policy estipulada

    }
} // end of namespace group