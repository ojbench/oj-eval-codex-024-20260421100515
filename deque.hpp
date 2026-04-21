#ifndef SJTU_DEQUE_HPP
#define SJTU_DEQUE_HPP
#include "exceptions.hpp"
#include <cstddef>
#include <vector>
namespace sjtu {

template<class T>
class deque {
    std::vector<T> data_;
    size_t version_ = 0;
public:
    class const_iterator;
    class iterator {
        friend class deque;
        deque *owner{};
        size_t idx{};
        size_t ver{};
        iterator(deque *o,size_t i):owner(o),idx(i),ver(o?o->version_:0){}
    public:
        iterator()=default;
        iterator operator+(const int &n) const { iterator it=*this; it.idx += n; return it; }
        iterator operator-(const int &n) const { iterator it=*this; it.idx -= n; return it; }
        int operator-(const iterator &rhs) const { if(owner!=rhs.owner) throw invalid_iterator(); return (int)idx - (int)rhs.idx; }
        iterator& operator+=(const int &n){ idx += n; return *this; }
        iterator& operator-=(const int &n){ idx -= n; return *this; }
        iterator operator++(int){ iterator tmp=*this; ++(*this); return tmp; }
        iterator& operator++(){ ++idx; return *this; }
        iterator operator--(int){ iterator tmp=*this; --(*this); return tmp; }
        iterator& operator--(){ --idx; return *this; }
        T& operator*() const { if(!owner||ver!=owner->version_||idx>=owner->data_.size()) throw invalid_iterator(); return owner->data_[idx]; }
        T* operator->() const noexcept { return owner? &owner->data_[idx] : nullptr; }
        bool operator==(const iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }
        bool operator!=(const iterator &rhs) const { return !(*this==rhs); }
        bool operator==(const const_iterator &rhs) const;
        bool operator!=(const const_iterator &rhs) const;
    };
    class const_iterator {
        friend class deque;
        const deque *owner{};
        size_t idx{};
        size_t ver{};
        const_iterator(const deque *o,size_t i):owner(o),idx(i),ver(o?o->version_:0){}
    public:
        const_iterator()=default;
        const_iterator(const iterator &other):owner(other.owner),idx(other.idx),ver(other.ver){}
        const_iterator operator+(const int &n) const { const_iterator it=*this; it.idx += n; return it; }
        const_iterator operator-(const int &n) const { const_iterator it=*this; it.idx -= n; return it; }
        int operator-(const const_iterator &rhs) const { if(owner!=rhs.owner) throw invalid_iterator(); return (int)idx - (int)rhs.idx; }
        const_iterator& operator+=(const int &n){ idx += n; return *this; }
        const_iterator& operator-=(const int &n){ idx -= n; return *this; }
        const_iterator operator++(int){ const_iterator tmp=*this; ++(*this); return tmp; }
        const_iterator& operator++(){ ++idx; return *this; }
        const_iterator operator--(int){ const_iterator tmp=*this; --(*this); return tmp; }
        const_iterator& operator--(){ --idx; return *this; }
        const T& operator*() const { if(!owner||ver!=owner->version_||idx>=owner->data_.size()) throw invalid_iterator(); return owner->data_[idx]; }
        const T* operator->() const noexcept { return owner? &owner->data_[idx] : nullptr; }
        bool operator==(const iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }
        bool operator==(const const_iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }
        bool operator!=(const iterator &rhs) const { return !(*this==rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this==rhs); }
    };

    deque()=default;
    deque(const deque &other)=default;
    ~deque()=default;
    deque &operator=(const deque &other)=default;

    T & at(const size_t &pos) { if(pos>=data_.size()) throw index_out_of_bound(); return data_[pos]; }
    const T & at(const size_t &pos) const { if(pos>=data_.size()) throw index_out_of_bound(); return data_[pos]; }
    T & operator[](const size_t &pos) { if(pos>=data_.size()) throw index_out_of_bound(); return data_[pos]; }
    const T & operator[](const size_t &pos) const { if(pos>=data_.size()) throw index_out_of_bound(); return data_[pos]; }
    const T & front() const { if(data_.empty()) throw container_is_empty(); return data_.front(); }
    const T & back() const { if(data_.empty()) throw container_is_empty(); return data_.back(); }
    iterator begin() { return iterator(this,0); }
    const_iterator cbegin() const { return const_iterator(this,0); }
    iterator end() { return iterator(this,data_.size()); }
    const_iterator cend() const { return const_iterator(this,data_.size()); }
    bool empty() const { return data_.empty(); }
    size_t size() const { return data_.size(); }
    void clear() { data_.clear(); ++version_; }
    iterator insert(iterator pos, const T &value) { if(pos.owner!=this||pos.ver!=version_) throw invalid_iterator(); data_.insert(data_.begin()+pos.idx,value); ++version_; return iterator(this,pos.idx); }
    iterator erase(iterator pos) { if(pos.owner!=this||pos.ver!=version_||pos.idx>=data_.size()) throw invalid_iterator(); data_.erase(data_.begin()+pos.idx); ++version_; return iterator(this,pos.idx); }
    void push_back(const T &value) { data_.push_back(value); ++version_; }
    void pop_back() { if(data_.empty()) throw container_is_empty(); data_.pop_back(); ++version_; }
    void push_front(const T &value) { data_.insert(data_.begin(), value); ++version_; }
    void pop_front() { if(data_.empty()) throw container_is_empty(); data_.erase(data_.begin()); ++version_; }
};

template<class T> inline bool deque<T>::iterator::operator==(const typename deque<T>::const_iterator &rhs) const { return owner==rhs.owner && idx==rhs.idx; }

template<class T> inline bool deque<T>::iterator::operator!=(const typename deque<T>::const_iterator &rhs) const { return !(*this==rhs); }

}
#endif
