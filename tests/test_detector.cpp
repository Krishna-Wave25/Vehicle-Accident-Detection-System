#include <cassert>
#include <iostream>
#include "../VehicleAccidentDetection/Detector.h"
int main() {
  using D=Detector; D d;
  d.sample(1,0); d.sample(2.9,20); assert(d.state==D::MONITOR); std::cout<<"PASS normal movement\n";
  d.sample(4.2,40); d.sample(1,60); assert(d.state==D::MONITOR); std::cout<<"PASS isolated spike rejected\n";
  d.sample(4,80); d.sample(4.2,200); assert(d.state==D::MONITOR); d.sample(4.1,220); assert(d.state==D::COUNTDOWN); std::cout<<"PASS sustained impact / gap filter\n";
  d.tick(500,true); assert(d.state==D::MONITOR); std::cout<<"PASS cancellation\n";
  d.sample(4.1,600); d.sample(4.2,620); d.tick(10619,false); assert(d.state==D::COUNTDOWN); d.tick(10620,false); assert(d.state==D::ALERT); std::cout<<"PASS 10 second timeout / alert\n";
  d.finish(); d.sample(5,10640); d.tick(20000,false); assert(d.state==D::LATCHED); std::cout<<"PASS duplicate alert suppressed\n";
  d.tick(20001,true); assert(d.state==D::MONITOR); std::cout<<"PASS manual re-arm\n";
  d.sample(NAN,20100); d.sample(4,20120); assert(d.state==D::MONITOR); std::cout<<"PASS invalid sample rejected\n";
  D w; w.sample(4,0xfffffff0); w.sample(4,4); w.tick(10004,false); assert(w.state==D::ALERT); std::cout<<"PASS timer rollover\n";
}
