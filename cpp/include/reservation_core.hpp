#pragma once
#include <stdint.h>
#include <stddef.h>
namespace reservation_core {
struct Slot { uint32_t start; uint32_t end; uint8_t units; };
class Capacity {
  Slot slots_[32]; size_t count_; uint8_t capacity_;
public:
  explicit Capacity(uint8_t capacity):count_(0),capacity_(capacity){}
  size_t size() const { return count_; }
  bool can_add(uint32_t start,uint32_t end,uint8_t units) const {
    if(start>=end || units==0 || units>capacity_ || count_>=32) return false;
    uint32_t points[66]; uint8_t deltas[66]; size_t n=0;
    points[n]=start; deltas[n++]=units; points[n]=end; deltas[n++]=0;
    for(size_t i=0;i<count_;++i) {
      points[n]=slots_[i].start; deltas[n++]=slots_[i].units;
      points[n]=slots_[i].end; deltas[n++]=0;
    }
    for(size_t i=0;i<n;i++) for(size_t j=i+1;j<n;j++)
      if(points[j]<points[i]) { uint32_t p=points[i];points[i]=points[j];points[j]=p; uint8_t d=deltas[i];deltas[i]=deltas[j];deltas[j]=d; }
    uint16_t used=0;
    for(size_t i=0;i<n;i++) {
      // Ends are processed before starts at equal instants (half-open intervals).
      for(size_t j=0;j<count_;++j) if(slots_[j].end==points[i]) used-=slots_[j].units;
      if(points[i]==end) used-=units;
      for(size_t j=0;j<count_;++j) if(slots_[j].start==points[i]) used+=slots_[j].units;
      if(points[i]==start) used+=units;
      if(used>capacity_) return false;
    }
    return true;
  }
  bool add(uint32_t start,uint32_t end,uint8_t units) {
    if(!can_add(start,end,units)) return false;
    slots_[count_++] = Slot{start,end,units}; return true;
  }
};
}
