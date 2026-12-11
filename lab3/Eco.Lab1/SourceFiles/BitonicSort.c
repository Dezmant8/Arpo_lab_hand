#include "SortState.h"

#include "CEcoLab1.h"

#define ALLOCATOR_LIMIT ((size_t)0xFFFFFFFFUL)

typedef struct BitonicStage {
    const unsigned char* input;
    uint32_t* order;
    size_t width;
    EcoCompare compare;
    uint32_t padded_count;
    uint32_t span;
    uint32_t stride;
} BitonicStage;

static int compare_indices(const BitonicStage* stage,
    uint32_t left, uint32_t right)
{
    int order;

    if (left == right) {
        return 0;
    }
    if (left == ECO_SORT_PADDING_INDEX) {
        return 1;
    }
    if (right == ECO_SORT_PADDING_INDEX) {
        return -1;
    }
    order = stage->compare(stage->input + (size_t)left * stage->width,
        stage->input + (size_t)right * stage->width);
    if (order != 0) {
        return order;
    }
    return left < right ? -1 : 1;
}

static void ECOCALLMETHOD compare_stage(void* context,
    uint32_t lane, uint32_t lanes)
{
    BitonicStage* stage = (BitonicStage*)context;
    uint32_t pair;
    uint32_t left;
    uint32_t right;
    uint32_t temporary;
    int comparison;
    int ascending;

    for (pair = lane; pair < stage->padded_count / 2; pair += lanes) {
        left = (pair / stage->stride) * (2 * stage->stride)
            + pair % stage->stride;
        right = left + stage->stride;
        comparison = compare_indices(stage, stage->order[left],
            stage->order[right]);
        ascending = (left & stage->span) == 0;
        if ((ascending && comparison > 0) || (!ascending && comparison < 0)) {
            temporary = stage->order[left];
            stage->order[left] = stage->order[right];
            stage->order[right] = temporary;
        }
    }
}

static int16_t run_network(BitonicStage* stage, CEcoLab1_1F6192CF* pCMe)
{
    int16_t status;
    const SortState* state = &pCMe->state;

    for (stage->span = 2; stage->span <= stage->padded_count;
        stage->span *= 2) {
        for (stage->stride = stage->span / 2; stage->stride != 0;
            stage->stride /= 2) {
            if (state->lanes == 1) {
                compare_stage(stage, 0, 1);
            }
            else {
                status = state->execute(state->executor_context,
                    compare_stage, stage, state->lanes);
                if (status != ERR_ECO_SUCCESS) {
                    return status;
                }
            }

            status = pCMe->Fire_OnSortStage(pCMe,
                stage->span, stage->stride, stage->order, stage->padded_count);
            if (status != 0) return status;
        }
    }
    return ERR_ECO_SUCCESS;
}

int16_t sort_state_run(CEcoLab1_1F6192CF* pCMe,
    void* base, size_t count, size_t width, EcoCompare compare)
{
    IEcoMemoryAllocator1* memory = pCMe->m_pIMem;
    BitonicStage stage;
    unsigned char* sorted;
    uint32_t index;
    uint32_t padded = 1;
    size_t byte_count;
    int16_t status;

    if (count == 0) {
        return ERR_ECO_SUCCESS;
    }
    if (base == 0 || compare == 0 || width == 0) {
        return ERR_ECO_INVALIDARG;
    }
    if (count > ALLOCATOR_LIMIT / width) {
        return ERR_ECO_INVALIDARG;
    }
    while ((size_t)padded < count) {
        if (padded > (uint32_t)(ALLOCATOR_LIMIT / (2 * sizeof(uint32_t)))) {
            return ERR_ECO_INVALIDARG;
        }
        padded *= 2;
    }

    if (count == 1) {
        return ERR_ECO_SUCCESS;
    }
    byte_count = count * width;
    stage.order = (uint32_t*)memory->pVTbl->Alloc(memory,
        padded * (uint32_t)sizeof(uint32_t));
    if (stage.order == 0) {
        return ERR_ECO_OUTOFMEMORY;
    }
    sorted = (unsigned char*)memory->pVTbl->Alloc(memory, (uint32_t)byte_count);
    if (sorted == 0) {
        memory->pVTbl->Free(memory, stage.order);
        return ERR_ECO_OUTOFMEMORY;
    }
    stage.input = (const unsigned char*)base;
    stage.width = width;
    stage.compare = compare;
    stage.padded_count = padded;
    for (index = 0; index < padded; ++index) {
        stage.order[index] = index < count ? index : ECO_SORT_PADDING_INDEX;
    }
    status = run_network(&stage, pCMe);
    if (status == ERR_ECO_SUCCESS) {
        for (index = 0; index < count; ++index) {
            memory->pVTbl->Copy(memory, sorted + (size_t)index * width,
                (void*)(stage.input + (size_t)stage.order[index] * width), (uint32_t)width);
        }
        memory->pVTbl->Copy(memory, base, sorted, (uint32_t)byte_count);
    }
    memory->pVTbl->Free(memory, sorted);
    memory->pVTbl->Free(memory, stage.order);
    return status;
}

void sort_state_initialize(SortState* state)
{
    state->lanes = 1;
    state->execute = 0;
    state->executor_context = 0;
}

int16_t sort_state_set_executor(SortState* state, uint32_t lanes,
    EcoSortExecute execute, void* context)
{
    if (lanes == 0 || lanes > ECO_SORT_MAX_LANES ||
        (lanes > 1 && execute == 0)) {
        return ERR_ECO_INVALIDARG;
    }
    state->lanes = lanes;
    state->execute = execute;
    state->executor_context = context;
    return ERR_ECO_SUCCESS;
}
