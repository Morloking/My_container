#pragma once

#include <utility>      // для move
#include <stdexcept>    // для out_of_range
#include <new>          // для new

namespace my_containers {

    template <class T>
    class Vector {
    public:
        // Конструкторы базовые
        Vector() : data(nullptr), mSize(0), mCapacity(0) {}

        explicit Vector(size_t size)
            : data(size ? new T[size] : nullptr), mSize(size), mCapacity(size) {
        }

        // Копирующий конструктор
        Vector(const Vector& other)
            : data(other.mSize ? new T[other.mSize] : nullptr),
            mSize(other.mSize),
            mCapacity(other.mSize) {
            try {
                for (size_t i = 0; i < mSize; ++i) {
                    data[i] = other.data[i];
                }
            }
            catch (...) {
                delete[] data;
                throw;
            }
        }

        // Перемещающий конструктор
        Vector(Vector&& other) noexcept
            : data(other.data), mSize(other.mSize), mCapacity(other.mCapacity) {
            other.data = nullptr;
            other.mSize = 0;
            other.mCapacity = 0;
        }

        // swap
        void swap(Vector& other) noexcept {
            std::swap(data, other.data);
            std::swap(mSize, other.mSize);
            std::swap(mCapacity, other.mCapacity);
        }

        // Копирующее присваивание (copy-and-swap)
        Vector& operator=(const Vector& other) {
            Vector temp(other);
            swap(temp);
            return *this;
        }

        // Перемещающее присваивание
        Vector& operator=(Vector&& other) noexcept {
            if (this != &other) {
                delete[] data;
                data = other.data;
                mSize = other.mSize;
                mCapacity = other.mCapacity;
                other.data = nullptr;
                other.mSize = 0;
                other.mCapacity = 0;
            }
            return *this;
        }

        // Доступ с проверкой
        T& at(size_t index) {
            if (index >= mSize) throw std::out_of_range("Vector::at");
            return data[index];
        }
        const T& at(size_t index) const {
            if (index >= mSize) throw std::out_of_range("Vector::at");
            return data[index];
        }

        // Доступ без проверки
        T& operator[](size_t index) { return data[index]; }
        const T& operator[](size_t index) const { return data[index]; }

        // Добавление в конец - перемещающее и копирующее
        void pushBack(T&& value) {
            if (mSize == mCapacity) {
                reserve(mCapacity == 0 ? 1 : mCapacity * 2);
            }
            new (data + mSize) T(std::move(value));
            ++mSize;
        }
        void pushBack(const T& value) {
            if (mSize == mCapacity) {
                reserve(mCapacity == 0 ? 1 : mCapacity * 2);
            }
            new (data + mSize) T(value);
            ++mSize;
        }

        // Удаление последнего
        void popBack() {
            if (mSize > 0) {
                data[mSize - 1].~T();
                --mSize;
            }
        }

        // Изменение размера
        void resize(size_t newSize) {
            if (newSize <= mSize) {
                for (size_t i = newSize; i < mSize; ++i) {
                    data[i].~T();
                }
                mSize = newSize;
            }
            else if (newSize > mSize && newSize <= mCapacity) {
                for (size_t i = mSize; i < newSize; ++i) {
                    new (data + i) T();          // значение по умолчанию
                }
                mSize = newSize;
            }
            else { // newSize > mCapacity
                T* newData = new T[newSize];
                // Перемещаем старые элементы
                for (size_t i = 0; i < mSize; ++i) {
                    newData[i] = std::move(data[i]);
                }
                // Создаём новые элементы
                for (size_t i = mSize; i < newSize; ++i) {
                    newData[i] = T();
                }
                delete[] data;
                data = newData;
                mCapacity = newSize;
                mSize = newSize;
            }
        }

        // Резервирование памяти
        void reserve(size_t newCapacity) {
            if (newCapacity > mCapacity) {
                T* newData = new T[newCapacity];
                try {
                    for (size_t i = 0; i < mSize; ++i) {
                        newData[i] = data[i];
                    }
                }
                catch (...) {
                    delete[] newData;
                    throw;
                }
                delete[] data;
                data = newData;
                mCapacity = newCapacity;
            }
        }

        // Очистка (ёмкость не меняется)
        void clear() {
            for (size_t i = 0; i < mSize; ++i) {
                data[i].~T();
            }
            mSize = 0;
        }

        // Вставка по индексу  - перемещающее и копирующее
        void insert(size_t index, T&& value) {
            if (index > mSize) throw std::out_of_range("Vector::insert");
            if (mSize == mCapacity) {
                reserve(mCapacity == 0 ? 1 : mCapacity * 2);
            }
            for (size_t i = mSize; i > index; --i) {
                new (data + i) T(std::move(data[i - 1]));
                data[i - 1].~T();
            }
            new (data + index) T(std::move(value));
            ++mSize;
        }

        void insert(size_t index, const T& value) {
            if (index > mSize) throw std::out_of_range("Vector::insert");
            if (mSize == mCapacity) {
                reserve(mCapacity == 0 ? 1 : mCapacity * 2);
            }
            for (size_t i = mSize; i > index; --i) {
                new (data + i) T(std::move(data[i - 1]));
                data[i - 1].~T();
            }
            new (data + index) T(value);
            ++mSize;
        }

        // Удаление по индексу
        void erase(size_t index) {
            if (index >= mSize) throw std::out_of_range("Vector::erase");
            data[index].~T();
            for (size_t i = index; i < mSize - 1; ++i) {
                new (data + i) T(std::move(data[i + 1]));
                data[i + 1].~T();
            }
            --mSize;
        }

        // Итераторы
        T* begin() { return data; }
        T* end() { return data + mSize; }
        const T* begin() const { return data; }
        const T* end() const { return data + mSize; }

        // Размер и ёмкость
        size_t size() const { return mSize; }
        size_t capacity() const { return mCapacity; }

        // Деструктор
        ~Vector() noexcept {
            delete[] data;
        }

    private:
        T* data;
        size_t mSize;
        size_t mCapacity;
    };

} 