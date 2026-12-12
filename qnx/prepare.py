#!/usr/bin/env python3
"""Generate Quantum C (K&R) from the shared C89 game, preserving its AST.
Requires pycparser and clang. Generated files belong in build/qnx, not src.
"""
from pathlib import Path
import argparse
import subprocess,re,json,copy
from pycparser import c_parser,c_ast,c_generator
parser=argparse.ArgumentParser()
parser.add_argument('--target', choices=('icon1','icon2'), default='icon1')
target=parser.parse_args().target
ROOT=Path(__file__).resolve().parents[1];OUT=ROOT/('build/qnx' if target=='icon1' else 'build/qnx-icon2');OUT.mkdir(parents=True,exist_ok=True)
for legacy in ['elks_main.c','elks_sound.h','elks_scene.h','elks_challenges.h','elks_title.h']:
 (OUT/legacy).unlink(missing_ok=True)
# Keep original encoded voices and expand to the native QNX frame protocol.
raw=(ROOT/'assets/voices/plant.vox').read_bytes();clips=json.loads((ROOT/'assets/voices/dialogue.json').read_text());bank=bytearray();offsets=[];counts=[]
for clip in clips:
 data=raw[clip['offset']:clip['offset']+clip['length']];pos=0;ks=[0]*10;frames=[]
 def bits(n):
  global pos
  v=0
  for _ in range(n):v=(v<<1)|((data[pos//8]>>(pos%8))&1);pos+=1
  return v
 while True:
  e=bits(4);pitch=0
  if e not in (0,15):
   repeat=bits(1);pitch=bits(6)
   if not repeat:
    for i,w in enumerate([5,5,4,4,4,4,4,3,3,3][:10 if pitch else 4]):ks[i]=bits(w)
   if not pitch:ks[4:]=[0]*6
  frames.append(bytes([e,pitch]+ks if e not in (0,15) else [e]+[0]*11))
  if e==15:break
 offsets.append(len(bank));counts.append(len(frames));bank.extend(b''.join(frames))
(OUT/'voices').write_bytes(bank)
(OUT/'songs').write_bytes((ROOT/'assets/voices/songs').read_bytes())
(OUT/'voice_index.h').write_text('static unsigned qnx_voice_offset[27]={'+','.join(map(str,offsets))+'};\nstatic unsigned qnx_voice_frames[27]={'+','.join(map(str,counts))+'};\n')
# Shared presentation, explicit native platform and audio adapters.
(OUT/'frontend.c').write_text(('#define PLANT_ICON2 1\n' if target=='icon2' else '')+'#define PLANT_RETAINED_RENDER 1\n#define PLANT_PLATFORM_HEADER "platform.h"\n#define PLANT_SOUND_HEADER "sound.h"\n'+(ROOT/'src/frontend.c').read_text())
for name in ['retained.h','scene.h','challenges.h','title.h','title_art.h','bluegrass.h','station_music.h','voice_clips.h']:
 (OUT/name).write_text((ROOT/'src'/name).read_text())
for name in ['platform.h','voice.h','sound.h','tasks.h','band.h','singing.h','singing_index.h','speech_worker.h']:(OUT/name).write_text((ROOT/'qnx'/name).read_text())
if target=='icon2':
 from icon2.gallery import compile_gallery
 compile_gallery(ROOT/"assets/icon2",OUT)
 from icon2.pump_art import compile_art
 compile_art(ROOT/'assets/icon2/quack-pump.png',OUT)
 from icon2.pump_score import write_bank
 write_bank(OUT/'pumpband')
 for name in ('audio2.h','video2.h','pump_scene.h','gallery_scene.h'):
  (OUT/name).write_bytes((ROOT/'qnx/icon2'/name).read_bytes())
units=['game.c','handoff.c','trends.c','scenario_pump.c','scenario_freshet.c','scenario_instrument.c','icon_graphics.c']
(OUT/'all.c').write_text('#define PLANT_GUEST_BUILD 1\n'+''.join('#include "'+str(ROOT/'src'/n)+'"\n' for n in units)+'#include "frontend.c"\n')
text=subprocess.check_output(['clang','-E','-P','-nostdinc','-I'+str(ROOT/'qnx/shim'),'-I'+str(OUT),'-I'+str(ROOT/'src'),str(OUT/'all.c')],text=True)
ast=c_parser.CParser().parse(text)
# Quantum C predates separate structure-member namespaces. Give each field
# a unique generated name, resolving accesses from the shared source types.
typedefs={};globals_={};structs={};fields={}
class Collect(c_ast.NodeVisitor):
 def visit_Typedef(self,n):typedefs[n.name]=n.type;self.generic_visit(n)
 def visit_Struct(self,n):
  if n.decls:
   key=n.name or 'anon'+str(len(structs));structs[id(n)]=key
   fields[id(n)]={d.name:d.type for d in n.decls}
  self.generic_visit(n)
Collect().visit(ast)
for n in ast.ext:
 if isinstance(n,c_ast.Decl):globals_[n.name]=n.type
 if isinstance(n,c_ast.FuncDef):globals_[n.decl.name]=n.decl.type
class Members(c_ast.NodeVisitor):
 def __init__(self):self.env=dict(globals_)
 def resolve(self,t):
  while isinstance(t,(c_ast.TypeDecl,c_ast.PtrDecl,c_ast.ArrayDecl,c_ast.FuncDecl)):t=t.type
  if isinstance(t,c_ast.IdentifierType) and len(t.names)==1 and t.names[0] in typedefs:return self.resolve(typedefs[t.names[0]])
  if isinstance(t,c_ast.Struct) and not t.decls:
   for node in struct_nodes:
    if node.name==t.name:return node
  return t
 def expr(self,n):
  if isinstance(n,c_ast.ID):return self.env.get(n.name)
  if isinstance(n,c_ast.UnaryOp):return self.expr(n.expr)
  if isinstance(n,c_ast.ArrayRef):return self.expr(n.name)
  if isinstance(n,c_ast.Cast):return n.to_type.type
  if isinstance(n,c_ast.FuncCall):return self.expr(n.name)
  if isinstance(n,c_ast.StructRef):
   t=self.resolve(self.expr(n.name));return fields.get(id(t),{}).get(n.field.name)
  return None
 def visit_FuncDef(self,n):
  old=self.env;self.env=dict(globals_)
  self.generic_visit(n);self.env=old
 def visit_Decl(self,n):
  if n.name:self.env[n.name]=n.type
  self.generic_visit(n)
 def visit_StructRef(self,n):
  t=self.resolve(self.expr(n.name))
  if id(t) not in structs:raise RuntimeError('Cannot resolve member '+str(n.coord)+' '+n.field.name)
  n.field.name=structs[id(t)]+'_'+n.field.name
  self.visit(n.name)
struct_nodes=[]
class StructNodes(c_ast.NodeVisitor):
 def visit_Struct(self,n):
  if n.decls and all(id(n)!=id(x) for x in struct_nodes):struct_nodes.append(n)
  self.generic_visit(n)
StructNodes().visit(ast);Members().visit(ast)
for node in struct_nodes:
 for d in node.decls:
  d.name=structs[id(node)]+'_'+d.name;t=d.type
  while not isinstance(t,c_ast.TypeDecl):t=t.type
  t.declname=d.name
class Normalize(c_ast.NodeVisitor):
 def visit_Decl(self,n):
  n.quals=[]
  if isinstance(n.type,c_ast.ArrayDecl) and n.type.dim is None and isinstance(n.init,c_ast.InitList):n.type.dim=c_ast.Constant('int',str(len(n.init.exprs)))
  self.generic_visit(n)
 def visit_TypeDecl(self,n):n.quals=[];self.generic_visit(n)
 def visit_PtrDecl(self,n):n.quals=[];self.generic_visit(n)
 def visit_IdentifierType(self,n):
  n.names=['int' if x=='void' else x for x in n.names]
  if 'long' in n.names and 'unsigned' in n.names:n.names.remove('unsigned')
 def visit_FuncCall(self,n):
  if isinstance(n.name,c_ast.ID) and n.name.name=="graphics_yield":n.name=c_ast.UnaryOp("*",n.name)
  self.generic_visit(n)
 def visit_Constant(self,n):
  if n.type not in ('string','char'):n.value=re.sub('[uU]','',n.value)
Normalize().visit(ast)
class KNR(c_generator.CGenerator):
 def visit_Decl(self,n,no_type=False):
  n=copy.deepcopy(n)
  class NoPrototypes(c_ast.NodeVisitor):
   def visit_FuncDecl(self,d):d.args=None;self.generic_visit(d)
  NoPrototypes().visit(n)
  return super().visit_Decl(n,no_type)

 def visit_FuncDef(self,n):
  args=n.decl.type.args
  params=[x for x in args.params if isinstance(x,c_ast.Decl)] if args else []
  decl=copy.deepcopy(n.decl);decl.type.args=None
  header=self.visit(decl);header=header[:-2]+'('+', '.join(x.name for x in params)+')'
  return header+'\n'+''.join(self.visit(x)+';\n' for x in params)+self.visit(n.body)+'\n'
 def visit_FuncDecl(self,n):
  save=n.args;n.args=None
  out=super().visit_FuncDecl(n);n.args=save;return out
# Preserve pointer return declarations required by the old implicit-int compiler.
source=KNR().visit(ast)
(OUT/'plant.c').write_text('/* GENERATED by qnx/prepare.py from shared game sources. */\n'+source)
hardware=(ROOT/'qnx/hw.a').read_text()
if target=='icon2':
 hardware=(ROOT/'qnx/icon2/ports.a').read_text()+hardware
(OUT/'hw.a').write_text(hardware)
print('Generated',len(source),'bytes C;',len(bank),'bytes voice bank;',sum(counts),'native speech frames')
# Quantum assembler has a small symbol arena. Separate compilation preserves
# one code/data address space but keeps each assembler input bounded.
for node in struct_nodes:
 if not node.name:node.name=structs[id(node)]
class Globalize(c_ast.NodeVisitor):
 def visit_FuncDef(self,n):n.decl.storage=[]
for n in ast.ext:
 if isinstance(n,c_ast.Decl) and 'static' in n.storage:n.storage.remove('static')
Globalize().visit(ast)
header=[];definitions=[];functions=[]
for n in ast.ext:
 if isinstance(n,c_ast.Typedef):header.append(KNR().visit(n)+';')
 elif isinstance(n,c_ast.Decl):
  if n.name is None:
   header.append(KNR().visit(n)+';');continue
  h=copy.deepcopy(n);h.init=None;h.storage=['extern'];header.append(KNR().visit(h)+';')
  if not isinstance(n.type,c_ast.FuncDecl) and 'extern' not in n.storage:definitions.append(n)
 elif isinstance(n,c_ast.FuncDef):
  h=copy.deepcopy(n.decl);h.storage=['extern'];header.append(KNR().visit(h)+';');functions.append(n)
class StructRefOnly(c_ast.NodeVisitor):
 def visit_Struct(self,n):n.decls=None
for n in definitions:StructRefOnly().visit(n)
(OUT/'shared.h').write_text('\n'.join(header)+'\n')
(OUT/'globals.c').write_text('#include "shared.h"\n'+'\n'.join(KNR().visit(n)+';' for n in definitions)+'\n')
groups=[];group=''
for n in functions:
 code=KNR().visit(n)
 if len(group)+len(code)>9000:groups.append(group);group=''
 group+=code
if group:groups.append(group)
for i,g in enumerate(groups):(OUT/('part%02d.c'%i)).write_text('#include "shared.h"\n'+g)
(OUT/'units.json').write_text(json.dumps(['globals.c']+['part%02d.c'%i for i in range(len(groups))]))
print('Separate compilation:',len(groups),'code units')
