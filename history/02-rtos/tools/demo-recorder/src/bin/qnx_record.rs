// Host-only QNX recorder. The game remains Quantum C; emulator core unchanged.
use std::{fs,io::{Write,BufWriter},process::{Command,Stdio},path::PathBuf};
use icon_core::session::Rig;
fn main() {
 let a:Vec<String>=std::env::args().collect();
 assert_eq!(a.len(),5,"recorder ROM DISK EVENTS.json OUTPUT_DIR");
 let out=PathBuf::from(&a[4]);fs::create_dir_all(&out).unwrap();
 let events:serde_json::Value=serde_json::from_slice(&fs::read(&a[3]).unwrap()).unwrap();
 let ev=events["events"].as_array().unwrap();
 let duration=events["duration"].as_u64().unwrap();
 let slot=if events["workstation"]==true {1} else {0};
 let mut rig=Rig::new(&fs::read(&a[1]).unwrap(),slot).unwrap();
 rig.ram_kb=1024;
 rig.power_on_fileserver(Some(fs::read(&a[2]).unwrap()),None).unwrap();
 rig.wait_login(0).unwrap();rig.login(0,&std::env::var("ICON_USER").unwrap(),&std::env::var("ICON_PASSWORD").unwrap()).unwrap();
 if slot==1 {rig.power_on_workstation(1).unwrap();rig.wait_login(1).unwrap();rig.login(1,&std::env::var("ICON_USER").unwrap(),&std::env::var("ICON_PASSWORD").unwrap()).unwrap();}
 rig.machine_mut(slot).unwrap().board.take_audio(22050);
 let origin=rig.seconds();
 let mut ff=Command::new("ffmpeg").args(["-y","-v","error","-f","rawvideo","-pixel_format","rgba","-video_size","640x240","-framerate","15","-i","-","-vf","scale=640:480:flags=neighbor","-c:v","libx264","-preset","veryfast","-crf","18","-pix_fmt","yuv420p"]).arg(out.join("capture-video.mp4")).stdin(Stdio::piped()).spawn().unwrap();
 let mut pixels=BufWriter::new(ff.stdin.take().unwrap());
 let mut pcm=BufWriter::new(fs::File::create(out.join("speaker.f32le")).unwrap());
 let mut idx=0;let mut samples=0usize;let mut peak=0f32;let mut release_frame=None;
 for frame in 0..duration*15 {
  let t=frame as f64/15.;
  if release_frame==Some(frame){rig.key(slot,0xc5).unwrap();release_frame=None;}
  while idx<ev.len() && ev[idx]["at"].as_f64().unwrap()<=t {
   let keys=ev[idx]["keys"].as_str().unwrap();
   if !keys.is_empty() {rig.type_text(slot,keys).unwrap();}
   if let Some(v)=ev[idx]["mouse"].as_array(){rig.trackball(slot,v[0].as_i64().unwrap() as i32,v[1].as_i64().unwrap() as i32).unwrap();}
   if ev[idx]["click"]==true{rig.key(slot,0x45).unwrap();release_frame=Some(frame+2);}
   eprintln!("{t:6.1}s {}",ev[idx]["caption"].as_str().unwrap());idx+=1;
  }
  while rig.seconds()-origin < (frame+1) as f64/15. {rig.step();}
  let b=&mut rig.machine_mut(slot).unwrap().board;
  for sample in b.take_audio(22050) {pcm.write_all(&sample.to_le_bytes()).unwrap();peak=peak.max(sample.abs());samples+=1;}
  pixels.write_all(&b.render_rgba()).unwrap();
 }
 pixels.flush().unwrap();drop(pixels);pcm.flush().unwrap();
 assert!(ff.wait().unwrap().success());

 
 fs::write(out.join("console.txt"),rig.screen(slot).unwrap()).unwrap();
 fs::write(out.join("capture.json"),serde_json::to_vec_pretty(&serde_json::json!({"frames":duration*15,"fps":15,"audio_rate":22050,"samples":samples,"audio_seconds":samples as f64/22050.,"video_seconds":duration,"peak":peak,"emulated_seconds":rig.seconds(),"audio_source":"actual ICON speaker and speech chip output from unchanged emulator core"})).unwrap()).unwrap();
 assert!(peak>0.05,"No sound captured");
 assert!((samples as f64/22050.-duration as f64).abs()<0.04,"Audio/video timing mismatch");
}
