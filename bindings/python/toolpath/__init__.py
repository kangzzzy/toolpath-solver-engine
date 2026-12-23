"""Direct bindings to the native Toolpath SDK."""
import ctypes as ct
from pathlib import Path
import sys


class _Info(ct.Structure):
    _fields_ = [("abi_version", ct.c_uint32), ("name", ct.c_char_p),
                ("version", ct.c_char_p)]


class _Module:
    def __init__(self):
        name = type(self).__name__
        library = name + ".dll" if sys.platform == "win32" else "lib" + name + ".so"
        self._dll = ct.CDLL(str(Path(__file__).parent / "native" / library))
        query = getattr(self._dll, "tp_" + name + "_info")
        query.argtypes = []
        query.restype = ct.POINTER(_Info)
        info = query().contents
        if info.abi_version != 1 or info.name.decode() != name:
            raise RuntimeError("Incompatible module: " + name)
        self.name = info.name.decode()
        self.version = info.version.decode()
        self.abi_version = info.abi_version


class Geometry(_Module):
    pass


class CollisionChecker(_Module):
    pass


class ToolpathGenerator(_Module):
    pass


class PathOptimizer(_Module):
    pass


class RoboticsSolver(_Module):
    pass


class MachineSolver(_Module):
    pass


class PostProcessor(_Module):
    pass
