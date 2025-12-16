/*
 *  \author Marta Almeida 108467
 *  \author Filipe Sousa 76639
 */

#include "somm25nm.h"

namespace group
{
    void simStepActivate()
    {
        // tenta ativar processos da SWP para a MEM
        // Prioridade aos nao bloqueados
        
        // verifica se ha processos na SWP
        if (swpHead == NULL)
            return;
        
        // verifica o maior bloco livre na MEM
        uint32_t sizeAvailable = memBiggestFreeBlock();
        
        if (sizeAvailable == 0)
            return; // sem memoria disponivel
        
        // tenta obter um processo da SWP nao bloqueado
        uint16_t pid = swpRetrieve(sizeAvailable, false);
        
        // se nao encontrar processo nao bloqueado, tenta bloqueado
        if (pid == 0)
            pid = swpRetrieve(sizeAvailable, true);
        
        // se nao encontrar nenhum processo, retorna
        if (pid == 0)
            return;
        
        // obtem o jid do processo
        uint32_t jid;
        pctGet(pid, PctJid, &jid);
        
        // obtem o tamanho de memoria necessaria
        uint32_t memSize;
        jobGet(jid, JobMemSize, &memSize);
        
        // Tenta alocar memoria
        uint32_t memAddr = memAlloc(pid, memSize);
        
        if (memAddr != 0)
        {
            // memoria alocada com sucesso
            pctSet(pid, PctMemAddr, &memAddr);
            
            // obtem o estado do processo
            PctProcessState state;
            pctGet(pid, PctState, &state);
            
            // atualiza o estado do processo
            if (state == S_READY)
            {
                
                state = READY;
                pctSet(pid, PctState, &state);
                
                // obtem a duracao do proximo burst de CPU
                double burstDuration;
                jobGet(jid, JobNextBurstDuration, &burstDuration);
                
                // insere o processo na fila de prontos
                rdyInsert(pid, simTime, burstDuration);
                
                // se houver processadores ociosos, agenda um DISPATCH
                if (simIdleHead != SIM_UNDEF_INDEX)
                {
                    feqInsert(simTime, DISPATCH, 0);
                }
            }
            else if (state == S_BLOCKED)
            {
                // processo estava suspenso bloqueado - passa para BLOQUEADO
                state = BLOCKED;
                pctSet(pid, PctState, &state);
                // processo permanece bloqueado, nao e necessario dispatch
            }
        }
        else
        {
            // falha na alocacao de memoria - devolve processo para a fila SWP
            PctProcessState state;
            pctGet(pid, PctState, &state);
            bool blocked = (state == S_BLOCKED);
            
            // reinsere o processo na SWP
            swpInsert(pid, memSize, blocked);
        }
    }
} // end of namespace group

