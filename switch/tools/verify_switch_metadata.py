#!/usr/bin/env python3
"""Verify identity, icon, NACP and (when available) an actual packaged game NRO."""
import argparse,hashlib,json,pathlib,struct
ROOT=pathlib.Path(__file__).resolve().parents[1]
def nacp(data):
 assert len(data)==0x4000,'NACP must be exactly 0x4000 bytes'
 names=[data[i*0x300:i*0x300+0x200].split(b'\0',1)[0].decode('utf-8') for i in range(16)]
 assert all(n=='Tube Jumpers: Expanded'for n in names[:12]),'incorrect application name'
 assert all(n in ['', 'Tube Jumpers: Expanded']for n in names[12:]),'incorrect optional language name'
 version=data[0x3060:0x3070].split(b'\0',1)[0].decode();assert version=='1.0.0','incorrect version'
 return {'title':names[0],'version':version,'language_entries_with_title':sum(bool(n)for n in names),'bytes':len(data)}
def elf(data):
 assert data[:6]==b'\x7fELF\x02\x01','Expected little-endian ELF64'
 assert struct.unpack_from('<H',data,18)[0]==183,'ELF must be AArch64, never desktop x86-64'
 # Architecture alone is necessary, not proof of libnx linkage or Switch compatibility.
 return {'elf':'AArch64 ELF64 (libnx linkage must be established by actual port build)'}
def jpeg(data):
 assert data[:2]==b'\xff\xd8','Icon must be JPEG'
 i=2
 while i<len(data):
  assert data[i]==255,'Invalid JPEG marker';i+=1
  while data[i]==255:i+=1
  marker=data[i];i+=1
  if marker in [0xd8,0xd9]:continue
  size=int.from_bytes(data[i:i+2],'big');block=data[i+2:i+size]
  if marker in [0xc0,0xc1,0xc2]:
   bits,h,w,channels=struct.unpack_from('>BHHB',block);assert marker==0xc0 and bits==8 and w==h==256 and channels==3,'Require baseline256x256 RGB JPEG';return {'format':'baseline JPEG','dimensions':[w,h],'bytes':len(data)}
  i+=size
 raise AssertionError('Missing JPEG frame')
def main():
 p=argparse.ArgumentParser();p.add_argument('--nacp');p.add_argument('--elf');p.add_argument('--nro');a=p.parse_args();meta=json.loads((ROOT/'platform/switch/metadata.json').read_text())
 assert meta['title']=='Tube Jumpers: Expanded'and meta['version']=='1.0.0' and meta['icon'] is not None
 icon=(ROOT/meta['icon']).read_bytes();report={'icon':jpeg(icon)}
 assert hashlib.sha256(icon).hexdigest()==meta['icon_sha256']
 assert hashlib.sha256((ROOT/meta['source_icon']).read_bytes()).hexdigest()==meta['png_sha256']
 if a.nacp:report['nacp']=nacp(pathlib.Path(a.nacp).read_bytes())
 if a.elf:report.update(elf(pathlib.Path(a.elf).read_bytes()))
 if a.nro:
  data=pathlib.Path(a.nro).read_bytes();assert data[0x10:0x14]==b'NRO0','Missing NRO header';base=struct.unpack_from('<I',data,0x18)[0];assert data[base:base+4]==b'ASET','Missing NRO asset section'
  io,sz,no,ns=struct.unpack_from('<QQQQ',data,base+8);assert sz==len(icon) and data[base+io:base+io+sz]==icon,'NRO icon differs from official conversion';report['nacp']=nacp(data[base+no:base+no+ns]);report['nro']='Identity assets verified; hardware execution not certified'
 print(json.dumps(report,ensure_ascii=False,indent=2))
if __name__=='__main__':main()
