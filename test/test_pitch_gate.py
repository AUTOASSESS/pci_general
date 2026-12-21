"""Run the C++ pitch gate tests: python3 -m pytest from the package."""
from pathlib import Path
import shutil
import subprocess
import pytest


def test_pitch_gate(tmp_path):
    compiler = shutil.which('c++')
    if compiler is None:
        pytest.skip('a C++ compiler is needed for the pitch gate test')
    package = Path(__file__).resolve().parents[1]
    executable = tmp_path / 'test_pitch_gate'
    subprocess.run([compiler, '-std=c++17', '-I', str(package / 'include'),
                    str(package / 'test/test_pitch_gate.cpp'), '-o', str(executable)],
                   check=True, capture_output=True)
    subprocess.run([str(executable)], check=True, capture_output=True)
