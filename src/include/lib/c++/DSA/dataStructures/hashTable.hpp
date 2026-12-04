#ifndef tablesHpp
#define tablesHpp
#include <stdlib.h>
#include "../../concepts.hpp"

template <
  typename keyDataType,
  typename valueDataType
>
class hashTableItem
{
  public:
    keyDataType key;
    valueDataType value;
    hashTableItem<keyDataType, valueDataType> *next;
};

template <
  typename keyDataType,
  typename valueDataType,
  typename sizeDataType = unsigned long long,
  typename capacityDataType = unsigned long long
>
requires unsignedNumber<sizeDataType> && unsignedNumber<capacityDataType>
class hashTable
{
  private:
    hashTableItem<keyDataType, valueDataType> **items;
    sizeDataType size = 0;
    capacityDataType capacity = 32;
    capacityDataType (*hashFunction)(keyDataType key) = [](keyDataType key)-> capacityDataType
    {
      capacityDataType hash = 0;
      if (sizeof key / sizeof *key == 1)
        return key % this->capacity;
      for (capacityDataType i = 0; key + i; i++)
        hash += 31 * key[i]
      return hash % this->capacity;
    };
  public:
    hashTable()
    {
      this->items = (hashTableItem<keyDataType, valueDataType> **) calloc(this->capacity, sizeof (hashTableItem<keyDataType, valueDataType> *));
      (*this->items)->key
    }

    hashTable(capacityDataType capacity)
    {
      this->capacity = capacity;
      this->items = (hashTableItem<keyDataType, valueDataType> **) calloc(this->capacity, sizeof (hashTableItem<keyDataType, valueDataType> *));
    }

    hashTable(hashTableItem<keyDataType, valueDataType> *items, capacityDataType capacity)
    {
      this->items = (hashTableItem<keyDataType, valueDataType> **) calloc(capacity, sizeof (hashTableItem<keyDataType, valueDataType> *));
      for (capacityDataType index = 0; index < capacity; index++, this->size = index)
      {
        *(this->items + this->hashFunction(index)) = (hashTableItem<keyDataType, valueDataType> *) malloc(sizeof (hashTableItem<keyDataType, valueDataType>));
      }
    }
    
    inline valueDataType at(keyDataType key)
    {
      return this->next[this->hashFunction(key)];
    }
    
    void insert(keyDataType key,valueDataType value)
    {
      if (this->items[this->hashFunction(key)])
      {
        this->items[this->hashFunction(key)].next.key = key;
        this->items[this->hashFunction(key)].next-> = key;
      }
      else
      {
        this->items[this->hashFunction(key)].key = key;
        this->items[this->hashFunction(key)].value = value;
        this->items[this->hashFunction(key)].next = NULL;
      }
    }
  
    ~hashTable()
    {
      free(this->items);
      this->items = NULL;
    }
};
#endif