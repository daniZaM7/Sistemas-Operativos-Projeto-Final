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

        /*
        // Unecessary!!! Remove after testing stage is complete. Maintain just in case
            REASON: Already defined in the Teachers rdy.cpp file using "require"
        
        // Verificar se a QUEUE do modulo READY está fechado 
        // require(rdyHead == RDY_UNDEF_NODE, "ERROR: rdy_open -> rdyHead : Module must be closed before it can be opened!");

        // Verificar se existe um POLICY establecida
        // require(rdyPolicy == RDY_UNDEF_POLICY, "ERROR rdyOpen -> rdyPolicy : Policy must be set/exist before opening");
        */

        // Caso a policy não seja as pretendidas manda Exception 
        if(policy != SPN && policy != HRRN && policy != SRT){
            throw Exception(ENOSYS, __func__);
        }

        rdyHead = nullptr; // READY Queue inicializada como vazia

        rdyPolicy = policy; // Iniciar READY POLICY com a policy estipulada

    }
} // end of namespace group