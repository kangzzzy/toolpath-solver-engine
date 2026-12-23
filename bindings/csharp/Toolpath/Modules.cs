using System;
using System.Runtime.InteropServices;

namespace Toolpath;

public abstract class Module
{
    [StructLayout(LayoutKind.Sequential)]
    private struct NativeInfo
    {
        public uint Abi;
        public IntPtr Name;
        public IntPtr Version;
    }

    public string Name { get; }
    public string Version { get; }
    public uint AbiVersion { get; }

    internal Module(IntPtr address)
    {
        var info = Marshal.PtrToStructure<NativeInfo>(address);
        Name = Marshal.PtrToStringUTF8(info.Name);
        Version = Marshal.PtrToStringUTF8(info.Version);
        AbiVersion = info.Abi;
        if (AbiVersion != 1 || Name != GetType().Name)
            throw new InvalidOperationException("Incompatible Toolpath module");
    }
}

public sealed class Geometry : Module
{
    [DllImport("Geometry", EntryPoint = "tp_Geometry_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public Geometry() : base(Query()) { }
}

public sealed class CollisionChecker : Module
{
    [DllImport("CollisionChecker", EntryPoint = "tp_CollisionChecker_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public CollisionChecker() : base(Query()) { }
}

public sealed class ToolpathGenerator : Module
{
    [DllImport("ToolpathGenerator", EntryPoint = "tp_ToolpathGenerator_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public ToolpathGenerator() : base(Query()) { }
}

public sealed class PathOptimizer : Module
{
    [DllImport("PathOptimizer", EntryPoint = "tp_PathOptimizer_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public PathOptimizer() : base(Query()) { }
}

public sealed class RoboticsSolver : Module
{
    [DllImport("RoboticsSolver", EntryPoint = "tp_RoboticsSolver_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public RoboticsSolver() : base(Query()) { }
}

public sealed class MachineSolver : Module
{
    [DllImport("MachineSolver", EntryPoint = "tp_MachineSolver_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public MachineSolver() : base(Query()) { }
}

public sealed class PostProcessor : Module
{
    [DllImport("PostProcessor", EntryPoint = "tp_PostProcessor_info", CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr Query();
    public PostProcessor() : base(Query()) { }
}
