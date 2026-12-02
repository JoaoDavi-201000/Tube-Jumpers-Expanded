#!/usr/bin/env python3
"""Check every runtime resource embedded in the actual NRO RomFS, byte for byte."""
import pathlib,struct,hashlib,json,sys
root=pathlib.Path(__file__).resolve().parents[1];data=pathlib.Path(sys.argv[1]).read_bytes();base=struct.unpack_from('<I',data,0x18)[0];offset,size=struct.unpack_from('<QQ',data,base+40);r=data[base+offset:base+offset+size];header=struct.unpack_from('<10Q',r);assert header[0]==0x50
_,dh,dhs,dm,dms,fh,fhs,fm,fms,fb=header
names={}
def dirname(i):
 if i in names:return names[i]
 p,s,ch,f,h,n=struct.unpack_from('<6I',r,dm+i);name=r[dm+i+24:dm+i+24+n].decode();names[i]=name if i==0 else '/'.join(filter(None,[dirname(p),name]));return names[i]
entries={};i=0
while i<fms:
 parent,sibling,off,length,h,n=struct.unpack_from('<IIQQII',r,fm+i);name=r[fm+i+32:fm+i+32+n].decode();path='/'.join(filter(None,[dirname(parent),name]));entries[path]=r[fb+off:fb+off+length];i+=(32+n+3)&~3
count=0
expected=set()
for folder in ['assets','data','licenses']:
 for p in (root/folder).rglob('*'):
  if not p.is_file():continue
  key=p.relative_to(root).as_posix();expected.add(key);assert key in entries,key;assert entries[key]==p.read_bytes(),key;count+=1
assert set(entries)==expected, sorted(set(entries)-expected)
assert not any(n.startswith('config/')or'PC_'in n or'Mobile_'in n for n in entries)
print(json.dumps({'romfs_bytes':size,'embedded_files':len(entries),'source_resource_files_verified':count,'all_resources_match':True},indent=2))
