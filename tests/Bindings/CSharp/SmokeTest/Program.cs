using Toolpath;

Module[] modules = { new Geometry(), new CollisionChecker(), new ToolpathGenerator(), new PathOptimizer(), new RoboticsSolver(), new MachineSolver(), new PostProcessor() };
foreach (var module in modules)
    System.Console.WriteLine($"{module.Name} {module.Version}");
