import importlib.util,pathlib,unittest,struct
ROOT=pathlib.Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('metadata',ROOT/'tools/verify_switch_metadata.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
class Metadata(unittest.TestCase):
 def test_real_generated_nacp(self):
  self.assertEqual(m.nacp((ROOT/'platform/switch/generated/TubeJumpers.nacp').read_bytes())['version'],'1.0.0')
 def test_release_icon_is_configured(self):
  import json
  self.assertIsNotNone(json.loads((ROOT/'platform/switch/metadata.json').read_text())['icon'])
 def test_wrong_title_rejected(self):
  b=bytearray((ROOT/'platform/switch/generated/TubeJumpers.nacp').read_bytes());b[0]=ord('X')
  with self.assertRaises(AssertionError):m.nacp(b)
 def test_wrong_version_rejected(self):
  b=bytearray((ROOT/'platform/switch/generated/TubeJumpers.nacp').read_bytes());b[0x3060]=ord('9')
  with self.assertRaises(AssertionError):m.nacp(b)
 def test_archived_icon_format(self):self.assertEqual(m.jpeg((ROOT/'platform/switch/icon.jpg').read_bytes())['dimensions'],[256,256])
 def test_png_is_not_runtime_icon(self):
  with self.assertRaises(AssertionError):m.jpeg((ROOT/'assets/branding/Tube_Jumpers_Expanded_LOGO.png').read_bytes())
 def test_desktop_elf_rejected(self):
  b=bytearray(64);b[:6]=b'\x7fELF\x02\x01';struct.pack_into('<H',b,18,62)
  with self.assertRaises(AssertionError):m.elf(b)
if __name__=='__main__':unittest.main()
