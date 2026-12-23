import toolpath

for name in "Geometry CollisionChecker ToolpathGenerator PathOptimizer RoboticsSolver MachineSolver PostProcessor".split():
    module = getattr(toolpath, name)()
    assert module.name == name and module.abi_version == 1 and module.version
    print(name, module.version)
