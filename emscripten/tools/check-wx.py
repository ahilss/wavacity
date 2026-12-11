import os, shlex, subprocess
from pathlib import Path
prefix=Path(os.environ['prefix']).resolve()
wx=str(prefix/'bin/wx-config')
assert prefix in Path(wx).resolve().parents
for args in [('--cxxflags',),('--libs','adv,base,core,html,net,qa,xml')]:
    for arg in shlex.split(subprocess.check_output([wx,*args],text=True)):
        val=arg[2:] if arg.startswith(('-I','-L')) else arg
        if val.startswith('/'):
            path=Path(val).resolve()
            assert prefix in path.parents and path.exists(), path
print('PASS: installed wxWidgets include and library paths')
