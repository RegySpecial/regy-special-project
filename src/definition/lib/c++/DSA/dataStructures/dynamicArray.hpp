#ifndef lib_cpp_DSA_dataStructures_dynamicArrayHpp
#define lib_cpp_DSA_dataStructures_dynamicArrayHpp
/*
*@description Header file where is defined the dynamic array data structure class of the dynamic array data structure library
*@author Regy Special
*@date (First version [Linux/Parrot OS]) 2026 March 7th Saturday, 16:12:08
*@license GNU General Public License to stop private corporation to not share source code
*/
#include <stdlib.h>
#include "../../typeConstraints/numbers.hpp"

template
<
  typename itemsDataType,
  typename sizeDataType = unsigned long long,
  typename capacityDataType = unsigned long long
>
requires unsignedNumber<sizeDataType> && unsignedNumber<capacityDataType>
class dynamicArray
{
  private:
    typedef dynamicArray<itemsDataType, sizeDataType, capacityDataType> dynamicArraySelf;

    typedef void (*forEach_callback)(itemsDataType);
    typedef void (*forEach1_callback)(itemsDataType, sizeDataType);
    typedef void (*forEach2_callback)(itemsDataType, sizeDataType, dynamicArraySelf *);
  
    typedef dynamicArraySelf (*filter_predicate)(itemsDataType);
    typedef dynamicArraySelf (*filter1_predicate)(itemsDataType, sizeDataType);
    typedef dynamicArraySelf (*filter2_predicate)(itemsDataType, sizeDataType, dynamicArraySelf *);
  
    typedef bool (*logicalPredicate_predicate)(itemsDataType);
    typedef bool (*logicalPredicate1_predicate)(itemsDataType, sizeDataType);
    typedef bool (*logicalPredicate2_predicate)(itemsDataType, sizeDataType, dynamicArraySelf *);
  
    typedef itemsDataType (*valueModification_callback)(itemsDataType);
    typedef itemsDataType (*valueModification1_callback)(itemsDataType, sizeDataType);
    typedef itemsDataType (*valueModification2_callback)(itemsDataType, sizeDataType, dynamicArraySelf *);
  
    template <typename accumulationValueDataType>
    using reduce_callback = accumulationValueDataType (*)(accumulationValueDataType, itemsDataType);
    template <typename accumulationValueDataType>
    using reduce1_callback = accumulationValueDataType (*)(accumulationValueDataType, itemsDataType, sizeDataType);
    template <typename accumulationValueDataType>
    using reduce2_callback = accumulationValueDataType (*)(accumulationValueDataType, itemsDataType, sizeDataType, dynamicArraySelf *);
  
    typedef bool (*comparisonFunction)(itemsDataType, itemsDataType);
    
    itemsDataType *items;
    sizeDataType size = 0;
    capacityDataType capacity = 32;
  public:
    dynamicArray()
    {
      this->items = (itemsDataType *) calloc(this->capacity, sizeof (itemsDataType));
      if (!this->items)
        return;
    }
  
    dynamicArray(capacityDataType capacity)
    {
      if (!capacity)
        return;
      this->capacity = capacity;
      this->items = (itemsDataType *) calloc(this->capacity, sizeof (itemsDataType));
      if (!this->items)
        return;
    }
  
    dynamicArray(itemsDataType *items, capacityDataType capacity)
    {
      if (!capacity)
        return;
      this->capacity = capacity;
      this->size = this->capacity;
      this->items = (itemsDataType *) calloc(this->capacity, sizeof (itemsDataType));
      if (!this->items)
        return;
      for (sizeDataType index = 0; index < this->size; index++)
        this->items[index] = items[index];
    }
    
    dynamicArray(sizeDataType size, capacityDataType capacity)
    {
      if (!capacity)
        return;
      this->size = size;
      this->capacity = capacity;
      this->items = (itemsDataType *) calloc(this->capacity, sizeof (itemsDataType));
      if (!this->items)
        return;
    }
    
    dynamicArray(itemsDataType *items, sizeDataType size, capacityDataType capacity)
    {
      if (!capacity)
        return;
      this->capacity = capacity;
      this->size = size;
      this->items = (itemsDataType *) calloc(this->capacity,sizeof (itemsDataType));
      if (!this->items)
        return;
      for (sizeDataType index = 0; index < this->size; index++)
        this->items[index] = items[index];
    }
    
    ~dynamicArray()
    {
      this->capacity = 0;
      this->size = 0;
      free(this->items);
      this->items = NULL;
    }

    inline itemsDataType *getItems() const
    {
      return this->items;
    }

    inline sizeDataType getSize() const
    {
      return this->size;
    }

    inline capacityDataType getCapacity() const
    {
      return this->capacity;
    }

    bool setSize(sizeDataType size)
    {
      if (size > this->capacity)
        return 0;
      
      for (sizeDataType i = size; i < this->size; i++)
        this->items[i] = 0;

      this->size = size;
      return 1;
    }
    
    bool setCapacity(capacityDataType capacity)
    {
      if (!capacity)
        return 0;
      
      this->items = realloc(this->items, sizeof (itemsDataType) * capacity);

      if (!this->items)
      {
        itemsDataType *oldItems = this->items;
        this->items = calloc(capacity, sizeof (itemsDataType));

        if (!this->items)
          return 0;
        
        for (capacityDataType i = 0; i < capacity; i++)
          this->items[i] = oldItems[i];
        
        free(oldItems);
        oldItems = nullptr;
      }

      for (capacityDataType i = capacity - 1; i > this->capacity; i--)
        this->items[i] = 0;
      
      this->capacity = capacity;
      
      return 1;
    }
  
    inline itemsDataType at(sizeDataType index)
    {
      return this->items[index];
    }
    
    bool insert(itemsDataType item, sizeDataType index)
    {
      if (index >= this->size)
        return 0;
    
      if (this->size == this->capacity)
      {
        this->capacity *= 2;
        this->items = (itemsDataType *) realloc(this->items, this->capacity * sizeof (itemsDataType));
        if (this->items)
          for (sizeDataType i = this->size + 1; i < this->capacity; this->items[i++] = 0);
        else
        {
          itemsDataType *oldItems = this->items;
          this->items = (itemsDataType *) calloc(this->capacity, sizeof (itemsDataType));
          if (!this->items)
            return 0;
          free(oldItems);
          oldItems = NULL;
        }
      }
      for (sizeDataType i = this->size; i > index; i--)
        this->items[i] = this->at(i - 1);
      this->items[index] = item;
      ++this->size;
      return 1;
    }
    
    bool remove(sizeDataType index)
    {
      if (index >= this->size)
        return 0;
      for (; index < this->size - 1; index++)
        this->items[index] = this->at(index + 1);
      this->items[this->size - 1] = 0;
      --this->size;
      return 1;
    }
    
    bool push(itemsDataType item)
    {
      if (this->size == this->capacity)
      {
        this->capacity *= 2;
        this->items = (itemsDataType *) realloc(this->items, this->capacity * sizeof (itemsDataType));
        if (this->items)
          for (sizeDataType i = this->size + 1; i < this->capacity; i++)
            this->items[i] = 0;
        else
        {
          itemsDataType *oldItems = this->items;
          this->items = (itemsDataType *) calloc(this->capacity,sizeof (itemsDataType));
          if (!this->items)
            return 0;
          free(oldItems);
          oldItems = NULL;
        }
      }
      this->items[this->size] = item;
      ++this->size;
      return 1;
    }
    
    inline bool pop()
    {
      return this->remove(this->size - 1);
    }
    
    void forEach(forEach_callback forEachFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        forEachFunction(this->at(index));
    }
    
    void forEach(forEach_callback forEachFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        forEachFunction(this->at(index));
    }
    
    void forEach(forEach_callback forEachFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        forEachFunction(this->at(left));
    }
    
    void forEach(forEach1_callback forEachFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        forEachFunction(this->at(index), index);
    }
    
    void forEach(forEach1_callback forEachFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        forEachFunction(this->at(index), index);
    }
    
    void forEach(forEach1_callback forEachFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        forEachFunction(this->at(left), left);
    }
    
    void forEach(forEach2_callback forEachFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        forEachFunction(this->at(index), index, this);
    }
    
    void forEach(forEach2_callback forEachFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        forEachFunction(this->at(index), index, this);
    }
    
    void forEach(forEach2_callback forEachFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        forEachFunction(this->at(left), left, this);
    }

    dynamicArraySelf filter(filter_predicate filterFunction)
    {
      dynamicArraySelf filteredDynamicArray(0, this->capacity);
      for (sizeDataType index = 0; index < this->size; index++)
        if (filterFunction(this->at(index)))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter_predicate filterFunction, sizeDataType size)
    {
      dynamicArraySelf filteredDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (filterFunction(this->at(index)))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter_predicate filterFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf filteredDynamicArray(0, this->capacity);
      for (; 0 <= left && left < right && right < this->size; left++)
        if (filterFunction(this->at(left)))
          filteredDynamicArray->push(this->at(left));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter1_predicate filterFunction)
    {
      dynamicArraySelf filteredDynamicArray;
      for (sizeDataType index = 0; index < this->size; index++)
        if (filterFunction(this->at(index), index))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter1_predicate filterFunction, sizeDataType size)
    {
      dynamicArraySelf filteredDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (filterFunction(this->at(index), index))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter1_predicate filterFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf filteredDynamicArray;
      for (; 0 <= left && left < right && right < this->size; left++)
        if (filterFunction(this->at(left), left))
          filteredDynamicArray->push(this->at(left));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter2_predicate filterFunction)
    {
      dynamicArraySelf filteredDynamicArray;
      for (sizeDataType index = 0; index < this->size; index++)
        if (filterFunction(this->at(index), index, this))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter2_predicate filterFunction, sizeDataType size)
    {
      dynamicArraySelf filteredDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (filterFunction(this->at(index), index, this))
          filteredDynamicArray->push(this->at(index));
      return filteredDynamicArray;
    }
    
    dynamicArraySelf filter(filter2_predicate filterFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf filteredDynamicArray;
      for (; 0 <= left && left < right && right < this->size; left++)
        if (filterFunction(this->at(left), left, this))
          filteredDynamicArray->push(this->at(left));
      return filteredDynamicArray;
    }
    
    bool every(logicalPredicate_predicate everyFunction)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < this->size; index++)
        everyCondition &= everyFunction(this->at(index));
      return everyCondition;
    }
    
    bool every(logicalPredicate_predicate everyFunction, sizeDataType size)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        everyCondition &= everyFunction(this->at(index));
      return everyCondition;
    }
    
    bool every(logicalPredicate_predicate everyFunction, sizeDataType left, sizeDataType right)
    {
      bool everyCondition = 1;
      for (; 0 <= left && left < right && right < this->size; left++)
        everyCondition &= everyFunction(this->at(left));
      return everyCondition;
    }
    
    bool every(logicalPredicate1_predicate everyFunction)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < this->size; index++)
        everyCondition &= everyFunction(this->at(index), index);
      return everyCondition;
    }
    
    bool every(logicalPredicate1_predicate everyFunction, sizeDataType size)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        everyCondition &= everyFunction(this->at(index), index);
      return everyCondition;
    }
    
    bool every(logicalPredicate1_predicate everyFunction, sizeDataType left, sizeDataType right)
    {
      bool everyCondition = 1;
      for (; 0 <= left && left < right && right < this->size; left++)
        everyCondition &= everyFunction(this->at(left), left);
      return everyCondition;
    }
    
    bool every(logicalPredicate2_predicate everyFunction)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < this->size; index++)
        everyCondition &= everyFunction(this->at(index), index, this);
      return everyCondition;
    }
    
    bool every(logicalPredicate2_predicate everyFunction, sizeDataType size)
    {
      bool everyCondition = 1;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        everyCondition &= everyFunction(this->at(index), index, this);
      return everyCondition;
    }
    
    bool every(logicalPredicate2_predicate everyFunction, sizeDataType left, sizeDataType right)
    {
      bool everyCondition = 1;
      for (; 0 <= left && left < right && right < this->size; left++)
        everyCondition &= everyFunction(this->at(left), left, this);
      return everyCondition;
    }
    
    bool some(logicalPredicate_predicate someFunction)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        someCondition |= someFunction(this->at(index));
      return someCondition;
    }
    
    bool some(logicalPredicate_predicate someFunction, sizeDataType size)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        someCondition |= someFunction(this->at(index));
      return someCondition;
    }
    
    bool some(logicalPredicate_predicate someFunction, sizeDataType left, sizeDataType right)
    {
      bool someCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        someCondition |= someFunction(this->at(left));
      return someCondition;
    }
    
    bool some(logicalPredicate1_predicate someFunction)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        someCondition |= someFunction(this->at(index), index);
      return someCondition;
    }
    
    bool some(logicalPredicate1_predicate someFunction, sizeDataType size)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        someCondition |= someFunction(this->at(index), index);
      return someCondition;
    }
    
    bool some(logicalPredicate1_predicate someFunction, sizeDataType left, sizeDataType right)
    {
      bool someCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        someCondition |= someFunction(this->at(left), left);
      return someCondition;
    }
    
    bool some(logicalPredicate2_predicate someFunction)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        someCondition |= someFunction(this->at(index), index, this);
      return someCondition;
    }
    
    bool some(logicalPredicate2_predicate someFunction, sizeDataType size)
    {
      bool someCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        someCondition |= someFunction(this->at(index), index, this);
      return someCondition;
    }
    
    bool some(logicalPredicate2_predicate someFunction, sizeDataType left, sizeDataType right)
    {
      bool someCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        someCondition |= someFunction(this->at(left), left, this);
      return someCondition;
    }
    
    bool xsome(logicalPredicate_predicate xsomeFunction)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index));
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate_predicate xsomeFunction, sizeDataType size)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index));
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate_predicate xsomeFunction, sizeDataType left, sizeDataType right)
    {
      bool xsomeCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        xsomeCondition ^= xsomeFunction(this->at(left));
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate1_predicate xsomeFunction)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index), index);
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate1_predicate xsomeFunction, sizeDataType size)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index), index);
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate1_predicate xsomeFunction, sizeDataType left, sizeDataType right)
    {
      bool xsomeCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        xsomeCondition ^= xsomeFunction(this->at(left), left);
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate2_predicate xsomeFunction)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index), index, this);
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate2_predicate xsomeFunction, sizeDataType size)
    {
      bool xsomeCondition = 0;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        xsomeCondition ^= xsomeFunction(this->at(index), index, this);
      return xsomeCondition;
    }
    
    bool xsome(logicalPredicate2_predicate xsomeFunction, sizeDataType left, sizeDataType right)
    {
      bool xsomeCondition = 0;
      for (; 0 <= left && left < right && right < this->size; left++)
        xsomeCondition ^= xsomeFunction(this->at(left), left, this);
      return xsomeCondition;
    }
    
    dynamicArraySelf map(valueModification_callback mapFunction)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index)));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification_callback mapFunction, sizeDataType size)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index)));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification_callback mapFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf mapDynamicArray;
      for (; 0 <= left && left < right && right < this->size; left++)
        mapDynamicArray->push(mapFunction(this->at(left)));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification1_callback mapFunction)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index), index));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification1_callback mapFunction, sizeDataType size)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index), index));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification1_callback mapFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf mapDynamicArray;
      for (; 0 <= left && left < right && right < this->size; left++)
        mapDynamicArray->push(mapFunction(this->at(left), left));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification2_callback mapFunction)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index), index, this));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification2_callback mapFunction, sizeDataType size)
    {
      dynamicArraySelf mapDynamicArray;
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        mapDynamicArray->push(mapFunction(this->at(index), index, this));
      return mapDynamicArray;
    }
    
    dynamicArraySelf map(valueModification2_callback mapFunction, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf mapDynamicArray;
      for (; 0 <= left && left < right && right < this->size; left++)
        mapDynamicArray->push(mapFunction(this->at(left), left, this));
      return mapDynamicArray;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce_callback<accumulationValueDataType> reductionFunction, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        accumulationValue = reductionFunction(this->at(index));
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce_callback<accumulationValueDataType> reductionFunction, sizeDataType size, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        accumulationValue = reductionFunction(this->at(index));
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce_callback<accumulationValueDataType> reductionFunction, sizeDataType left, sizeDataType right, accumulationValueDataType accumulationValue)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        accumulationValue = reductionFunction(this->at(left));
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce1_callback<accumulationValueDataType> reductionFunction, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        accumulationValue = reductionFunction(this->at(index), index);
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce1_callback<accumulationValueDataType> reductionFunction, sizeDataType size, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        accumulationValue = reductionFunction(this->at(index), index);
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce1_callback<accumulationValueDataType> reductionFunction, sizeDataType left, sizeDataType right, accumulationValueDataType accumulationValue)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        accumulationValue = reductionFunction(this->at(left), left);
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce2_callback<accumulationValueDataType> reductionFunction, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        accumulationValue = reductionFunction(this->at(index), index, this);
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce2_callback<accumulationValueDataType> reductionFunction, sizeDataType size, accumulationValueDataType accumulationValue)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        accumulationValue = reductionFunction(this->at(index), index, this);
      return accumulationValue;
    }
    
    template <typename accumulationValueDataType>
    accumulationValueDataType reduce(reduce2_callback<accumulationValueDataType> reductionFunction, sizeDataType left, sizeDataType right, accumulationValueDataType accumulationValue)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        accumulationValue = reductionFunction(this->at(left), left, this);
      return accumulationValue;
    }
  
    itemsDataType find(logicalPredicate_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index)))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index)))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left)))
          return this->at(left);
      return;
    }
  
    itemsDataType find(logicalPredicate1_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index), index))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate1_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index), index))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate1_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left), left))
          return this->at(left);
      return;
    }
  
    itemsDataType find(logicalPredicate2_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index), index, this))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate2_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index), index, this))
          return this->at(index);
      return;
    }
  
    itemsDataType find(logicalPredicate2_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left), left, this))
          return this->at(left);
      return;
    }
  
    sizeDataType findIndex(logicalPredicate_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index)))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index)))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left)))
          return left;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate1_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index), index))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate1_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index), index))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate1_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left), left))
          return left;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate2_predicate searchFunction)
    {
      for (sizeDataType index = 0; index < this->size; index++)
        if (searchFunction(this->at(index), index, this))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate2_predicate searchFunction, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size; index++)
        if (searchFunction(this->at(index), index, this))
          return index;
      return;
    }
  
    sizeDataType findIndex(logicalPredicate2_predicate searchFunction, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size; left++)
        if (searchFunction(this->at(left), left, this))
          return left;
      return;
    }
    
    void sort(comparisonFunction comparison, sizeDataType left, sizeDataType right)
    {
      if (0 <= left && left < right && right < this->size)
      {
        sizeDataType i = left - 1;
        itemsDataType tmp;
        for (; left < right; left++)
        {
          if (comparison(this->at(left), this->at(right)))
          {
            i++;
            tmp = this->at(i);
            this->items[i] = this->at(left);
            this->items[left] = tmp;
          }
        }
        i++;
        tmp = this->at(i);
        this->items[i] = this->at(right);
        this->items[right] = tmp;
        this->sort(comparison, left, i - 1);
        this->sort(comparison, i + 1, right);
      }
    }
    
    inline void sort(comparisonFunction comparison, sizeDataType size)
    {
      this->sort(comparison, 0, size - 1);
    }
    
    inline void sort(comparisonFunction comparison)
    {
      this->sort(comparison, this->size);
    }
    
    void reverse()
    {
      for (sizeDataType index = 0; index < this->size / 2; index++)
      {
        itemsDataType tmp = this->at(index);
        this->items[index] = this->at(this->size - index - 1);
        this->items[this->size - index-1] = tmp;
      }
    }
    
    void reverse(sizeDataType size)
    {
      for (sizeDataType index = 0; index < size / 2 && size <= this->size; index++)
      {
        itemsDataType tmp = this->at(index);
        this->items[index] = this->at(this->size - index - 1);
        this->items[this->size - index - 1] = tmp;
      }
    }
    
    void reverse(sizeDataType left, sizeDataType right)
    {
      for (;0 <= left && left < right / 2 && right < this->size; left++)
      {
        itemsDataType tmp = this->at(left);
        this->items[left] = this->items[this->size - left - 1];
        this->items[this->size - left - 1] = tmp;
      }
    }
    
    void merge(dynamicArraySelf *sourceDynamicArray)
    {
      for (sizeDataType index = 0; index < sourceDynamicArray->size; index++)
        this->push(sourceDynamicArray->at(index));
    }
    
    void merge(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= sourceDynamicArray->size; index++)
        this->push(sourceDynamicArray->at(index));
    }
    
    void merge(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < sourceDynamicArray->size; left++)
        this->push(sourceDynamicArray->at(left));
    }
    
    void copy(dynamicArraySelf *sourceDynamicArray)
    {
      for (sizeDataType index = 0; index < this->size && index < sourceDynamicArray->size; index++)
        this->items[index] = sourceDynamicArray->at(index);
    }
    
    void copy(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      for (sizeDataType index = 0; index < size && size <= this->size && size <= sourceDynamicArray->size; index++)
        this->items[index] = sourceDynamicArray->at(index);
    }
    
    void copy(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      for (; 0 <= left && left < right && right < this->size && right < sourceDynamicArray->size; left++)
        this->items[left] = sourceDynamicArray->at(left);
    }
    
    dynamicArraySelf join(dynamicArraySelf *sourceDynamicArray)
    {
      dynamicArraySelf returnSet(this->items, this->size, this->capacity);
      returnSet.merge(sourceDynamicArray);
      
      for (sizeDataType i = 0; i < returnSet.size - 1; i++)
        for (sizeDataType j = i + 1; j < returnSet.size;)
          if (returnSet.at(i) == returnSet.at(j))
            returnSet.remove(j);
          else
            j++;
      
      return returnSet;
    }
    
    dynamicArraySelf join(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      dynamicArraySelf returnSet(this->items, this->size, this->capacity);
      returnSet.merge(sourceDynamicArray, size);
       
      for (sizeDataType i = 0; i < returnSet.size - 1; i++)
        for (sizeDataType j = i + 1; j < returnSet.size;)
          if (returnSet.at(i) == returnSet.at(j))
            returnSet.remove(j);
          else
            j++;
      
      return returnSet;
    }
    
    dynamicArraySelf join(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf returnSet(this->items, this->size, this->capacity);
      returnSet.merge(sourceDynamicArray, left, right);
       
      for (sizeDataType i = 0; i < returnSet.size - 1; i++)
        for (sizeDataType j = i + 1; j < returnSet.size;)
          if (returnSet.at(i) == returnSet.at(j))
            returnSet.remove(j);
          else
            j++;
      
      return returnSet;
    }
    
    dynamicArraySelf intersect(dynamicArraySelf *sourceDynamicArray)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = 0; thisIndex < this->size; thisIndex++)
        for (sizeDataType sourceIndex = 0; sourceIndex < sourceDynamicArray->size; sourceIndex++)
          if (sourceDynamicArray->at(sourceIndex) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(sourceIndex));
      
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }
    
    dynamicArraySelf intersect(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = 0; thisIndex < size && size <= this->size; thisIndex++)
        for (sizeDataType sourceIndex = 0; sourceIndex < size && size <= sourceDynamicArray->size; sourceIndex++)
          if (sourceDynamicArray->at(sourceIndex) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(sourceIndex));
       
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }
    
    dynamicArraySelf intersect(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = left; 0 <= thisIndex && thisIndex < right && right < this->size; thisIndex++)
        for (; 0 <= left && left < right && right < sourceDynamicArray->size; left++)
          if (sourceDynamicArray->at(left) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(left));
  
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }
  
    dynamicArraySelf discrimate(dynamicArraySelf *sourceDynamicArray)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = 0; thisIndex < this->size; thisIndex++)
        for (sizeDataType sourceIndex = 0; sourceIndex < sourceDynamicArray->size; sourceIndex++)
          if (sourceDynamicArray->at(sourceIndex) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(sourceIndex));
      
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }
    
    dynamicArraySelf discrimate(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = 0; thisIndex < size && size <= this->size; thisIndex++)
        for (sizeDataType sourceIndex = 0; sourceIndex < size && size <= sourceDynamicArray->size; sourceIndex++)
          if (sourceDynamicArray->at(sourceIndex) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(sourceIndex));
      
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }
    
    dynamicArraySelf discrimate(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      dynamicArraySelf returnDynamicArray;
      for (sizeDataType thisIndex = left; 0 <= thisIndex && thisIndex < right && right < this->size; thisIndex++)
        for (; 0 <= left && left < right && right < sourceDynamicArray->size; left++)
          if (sourceDynamicArray->at(left) == this->at(thisIndex))
            returnDynamicArray.push(sourceDynamicArray->at(left));
  
      for (sizeDataType i = 0; i < returnDynamicArray->size - 1; i++)
        for (sizeDataType j = i + 1; j < returnDynamicArray->size;)
          if (returnDynamicArray->at(i) == returnDynamicArray->at(j))
            returnDynamicArray->remove(j);
          else
            j++;
      
      return returnDynamicArray;
    }

    dynamicArray<sizeDataType, sizeDataType, capacityDataType>
    search(dynamicArraySelf *sourceDynamicArray)
    {
      dynamicArray<sizeDataType, sizeDataType, capacityDataType> occurences;
      sizeDataType *longestPrefixSuffixTable = (sizeDataType *) calloc(sourceDynamicArray->size, sizeof (sizeDataType));
      for
      (
        sizeDataType position = 1,
                     candidate = 0;
        position < sourceDynamicArray->size;
      )
      {
        if (sourceDynamicArray->at(position) == sourceDynamicArray->at(candidate))
        {
          candidate++;
          longestPrefixSuffixTable[position] = candidate;
          position++;
        }
        else if (candidate)
          candidate = longestPrefixSuffixTable[candidate - 1];
        else
        {
          longestPrefixSuffixTable[position] = 0;
          position++;
        }
      }

      for
      (
        sizeDataType thisIndex = 0,
                     sourceIndex = 0;
        thisIndex < this->size;
      )
      {
        if (this->at(thisIndex) == sourceDynamicArray->at(sourceIndex))
        {
          thisIndex++;
          sourceIndex++;
          if (sourceIndex == sourceDynamicArray->size)
          {
            occurences.push(thisIndex - sourceIndex);
            sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
          }
        }
        else if (sourceIndex)
          sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
        else
          thisIndex++;
      }
      
      free(longestPrefixSuffixTable);
      longestPrefixSuffixTable = nullptr;

      return occurences;
    }

    dynamicArray<sizeDataType, sizeDataType, capacityDataType>
    search(dynamicArraySelf *sourceDynamicArray, sizeDataType size)
    {
      dynamicArray<sizeDataType, sizeDataType, capacityDataType> occurences;
      sizeDataType *longestPrefixSuffixTable = (sizeDataType *) calloc(sourceDynamicArray->size, sizeof (sizeDataType));
      for
      (
        sizeDataType position = 1,
                     candidate = 0;
        position < sourceDynamicArray->size;
      )
      {
        if (sourceDynamicArray->at(position) == sourceDynamicArray->at(candidate))
        {
          candidate++;
          longestPrefixSuffixTable[position] = candidate;
          position++;
        }
        else if (candidate)
          candidate = longestPrefixSuffixTable[candidate - 1];
        else
        {
          longestPrefixSuffixTable[position] = 0;
          position++;
        }
      }

      for
      (
        sizeDataType thisIndex = 0,
                     sourceIndex = 0;
        thisIndex < size && size < this->size;
      )
      {
        if (this->at(thisIndex) == sourceDynamicArray->at(sourceIndex))
        {
          thisIndex++;
          sourceIndex++;
          if (sourceIndex == sourceDynamicArray->size)
          {
            occurences.push(thisIndex - sourceIndex);
            sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
          }
        }
        else if (sourceIndex)
          sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
        else
          thisIndex++;
      }
      
      free(longestPrefixSuffixTable);
      longestPrefixSuffixTable = nullptr;

      return occurences;
    }

    dynamicArray<sizeDataType, sizeDataType, capacityDataType>
    search(dynamicArraySelf *sourceDynamicArray, sizeDataType left, sizeDataType right)
    {
      dynamicArray<sizeDataType, sizeDataType, capacityDataType> occurences;
      sizeDataType *longestPrefixSuffixTable = (sizeDataType *) calloc(sourceDynamicArray->size, sizeof (sizeDataType));
      for
      (
        sizeDataType position = 1,
                     candidate = 0;
        position < sourceDynamicArray->size;
      )
      {
        if (sourceDynamicArray->at(position) == sourceDynamicArray->at(candidate))
        {
          candidate++;
          longestPrefixSuffixTable[position] = candidate;
          position++;
        }
        else if (candidate)
          candidate = longestPrefixSuffixTable[candidate - 1];
        else
        {
          longestPrefixSuffixTable[position] = 0;
          position++;
        }
      }

      for (sizeDataType sourceIndex = 0; 0 <= left && left < right && right < this->size;)
      {
        if (this->at(left) == sourceDynamicArray->at(sourceIndex))
        {
          left++;
          sourceIndex++;
          if (sourceIndex == sourceDynamicArray->size)
          {
            occurences.push(left - sourceIndex);
            sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
          }
        }
        else if (sourceIndex)
          sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
        else
          left++;
      }
      
      free(longestPrefixSuffixTable);
      longestPrefixSuffixTable = nullptr;

      return occurences;
    }

    dynamicArray<dynamicArraySelf, sizeDataType, capacityDataType>
    split(dynamicArraySelf *sourceDynamicArray)
    {
      dynamicArray<sizeDataType, sizeDataType, capacityDataType> occurences = this->search(sourceDynamicArray);      
      dynamicArray<dynamicArraySelf, sizeDataType, capacityDataType> splitArray(occurences.getSize());

      for (sizeDataType i = 0; i < occurences.getSize(); i++)
        for (sizeDataType j = i; j < occurences.at(i); j++)
          splitArray.at(i).push(this->at(j));
      
      return splitArray;
    }

    void leftShift(sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(0);
        for (sizeDataType i = 0; i < this->size - 1; i++)
          this->items[i] = this->at(i + 1);
        this->items[this->size - 1] = first * fill;
      }
    }

    void leftShift(sizeDataType size, sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(0);
        for (sizeDataType i = 0; i < size - 1 && size <= this->size; i++)
          this->items[i] = this->at(i + 1);
        this->items[size - 1] = first * fill;
      }
    }

    void leftShift(sizeDataType left, sizeDataType right, sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(left);
        for (; 0 <= left && left < right - 1 && right < this->size; left++)
          this->items[left] = this->at(left + 1);
        this->items[right] = first * fill;
      }
    }

    void rightShift(sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(this->size - 1);
        for (sizeDataType i = this->size - 1; i > 0; i--)
          this->items[i] = this->at(i - 1);
        *this->items = first * fill;
      }
    }

    void rightShift(sizeDataType size, sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(size - 1);
        for (sizeDataType i = size - 1; i > 0 && size <= this->size; i--)
          this->items[i] = this->at(i - 1);
        *this->items = first * fill;
      }
    }

    void rightShift(sizeDataType left, sizeDataType right, sizeDataType step, bool fill = 0)
    {
      for (sizeDataType a = 0; a < step; a++)
      {
        itemsDataType first = this->at(right);
        for (; 0 <= left && right > left && right < this->size; right--)
          this->items[right] = this->at(right - 1);
        *this->items = first * fill;
      }
    }
};
#endif