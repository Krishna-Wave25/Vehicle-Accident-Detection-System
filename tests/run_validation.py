"""Host-only validation; does not compile against the ESP32 core or contact a network."""
import pathlib, shutil, subprocess, tempfile
root=pathlib.Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as tmp:
    t=pathlib.Path(tmp); src=t/'firmware'; shutil.copytree(root/'VehicleAccidentDetection',src)
    cfg=src/'config.h'; cfg.write_text(cfg.read_text().replace('ENABLE_SMS=false','ENABLE_SMS=true').replace('ALERT_PHONE[]=""','ALERT_PHONE[]="+00000000000"'))
    mock=root/'tests/mock'
    exe=t/'detector'; subprocess.run(['g++','-std=c++11',str(root/'tests/test_detector.cpp'),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
    exe=t/'integration'; subprocess.run(['g++','-std=c++11','-I'+str(mock),'-I'+str(src),'-x','c++',str(src/'VehicleAccidentDetection.ino'),*[str(f) for f in src.glob('*.cpp')],str(mock/'integration.cpp'),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
