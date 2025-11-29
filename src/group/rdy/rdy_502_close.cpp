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
    void rdyClose()
    {
        // confirmar que a lista encontra-se aberta
        require(rdyHead != RDY_UNDEF_NODE, "ERROR: rdy_close -> rdyHead : Module must be opened before it can be closed!");

        // confirmar que a policy está definida
        require(rdyPolicy != RDY_UNDEF_POLICY, "ERROR: rdy_close -> rdyPolicy : Module must have a Policy set before it can be closed! ");
            
        // precorrer toda a lista e dar delete a todos os nós até ficar vazia
        while(!rdyIsEmpty()){
            RdyNode* nodeToDelete = rdyHead;
            rdyHead = rdyHead->next;
            delete nodeToDelete;            
        }

        // MArcar/"Forçar" lista e policy a null (FECHAR)
        rdyHead = RDY_UNDEF_NODE;
        rdyPolicy = RDY_UNDEF_POLICY;

        //throw Exception(ENOSYS, __func__);
    }
} // end of namespace group


