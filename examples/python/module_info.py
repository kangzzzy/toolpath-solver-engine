"""Read module metadata from the installed Toolpath wheel."""
from toolpath import RoboticsSolver


if __name__ == "__main__":
    solver = RoboticsSolver()
    print(f"{solver.name} {solver.version} (ABI {solver.abi_version})")
