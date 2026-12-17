use std::{fs,collections::HashMap};
use icon_core::session::Rig;
fn main(){
 let a:Vec<String>=std::env::args().collect();
 let mut r=Rig::new(&fs::read(&a[1]).unwrap(),1).unwrap();r.ram_kb=1024;
 r.power_on_fileserver(Some(fs::read(&a[2]).unwrap()),None).unwrap();r.wait_login(0).unwrap();r.login(0,&std::env::var("ICON_USER").unwrap(),&std::env::var("ICON_PASSWORD").unwrap()).unwrap();
 r.power_on_workstation(1).unwrap();r.wait_login(1).unwrap();r.login(1,&std::env::var("ICON_USER").unwrap(),&std::env::var("ICON_PASSWORD").unwrap()).unwrap();
 r.type_text(1,"sh /plant/run\r").unwrap();r.idle(10.);
 let mut hist=HashMap::new();
 for _ in 0..20000{r.step();let g=r.machine(1).unwrap().cpu.regs();*hist.entry((g.cs,g.ip)).or_insert(0u32)+=1;}
 let mut h:Vec<_>=hist.into_iter().collect();h.sort_by_key(|v|std::cmp::Reverse(v.1));println!("hot {:?}",&h[..h.len().min(15)]);
 let m=r.machine(1).unwrap();println!("regs {:?}",m.cpu.regs());fs::write(&a[3],&m.board.ram).unwrap();
 println!("{}",r.screen(1).unwrap());
}
