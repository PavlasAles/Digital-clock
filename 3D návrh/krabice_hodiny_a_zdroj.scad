// Krabice na desky hodiny (250x96.5) + zdroj (250x35), otevrena vana
pcb_w=250; zdroj_h=35; hodiny_h=96.5; gap=2; clr=0.5;
wall=2.4; floor_t=2; H=36; R=3.5;
stand_h=6; stand_od=9; hole_d=3.6;
cw=pcb_w+2*clr; ch=zdroj_h+gap+hodiny_h+2*clr; ow=cw+2*wall; oh=ch+2*wall;
module rr(w,h,r,z){ translate([0,0,0]) linear_extrude(z) offset(r=r) square([w-2*r,h-2*r],center=true); }
// otvory v deskach: [x,y] od leveho horniho rohu desky, KiCad (y dolu)
zdroj_holes=[[4.5,4.5],[245.5,4.5],[245.5,30.5],[4.5,30.5]];
hodiny_holes=[[4.87,5],[245.37,4.5],[4.37,92],[245.37,92]];
y_z=ch/2-clr; y_h=y_z-zdroj_h-gap;
difference(){
  union(){
    difference(){
      rr(ow,oh,R,H);
      translate([0,0,floor_t]) rr(cw,ch,0.5,H);
    }
    for(p=zdroj_holes) translate([-pcb_w/2+p[0], y_z-p[1], floor_t-0.6]) cylinder(d=stand_od,h=stand_h+0.6,$fn=48);
    for(p=hodiny_holes) translate([-pcb_w/2+p[0], y_h-p[1], floor_t-0.6]) cylinder(d=stand_od,h=stand_h+0.6,$fn=48);
  }
  for(p=zdroj_holes) translate([-pcb_w/2+p[0], y_z-p[1], 0.8]) cylinder(d=hole_d,h=20,$fn=32);
  for(p=hodiny_holes) translate([-pcb_w/2+p[0], y_h-p[1], 0.8]) cylinder(d=hole_d,h=20,$fn=32);
}
