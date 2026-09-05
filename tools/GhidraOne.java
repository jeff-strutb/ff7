// Headless: decompile functions listed (hex VAs, one per line) in a file; write <va>.c and signatures.txt
// -postScript GhidraOne.java <out_dir> <list_file>
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.util.task.ConsoleTaskMonitor;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class GhidraOne extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args[0];
        new File(out).mkdirs();
        List<String> vas = Files.readAllLines(Paths.get(args[1]));
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        AddressSpace space = currentProgram.getAddressFactory().getDefaultAddressSpace();
        PrintWriter sig = new PrintWriter(new FileWriter(new File(out, "signatures.txt")));
        for (String a : vas) {
            a = a.trim();
            if (a.isEmpty()) continue;
            long va = Long.parseLong(a.replace("0x", ""), 16);
            Address addr = space.getAddress(va);
            Function f = fm.getFunctionContaining(addr);
            if (f == null) {
                new CreateFunctionCmd(addr).applyTo(currentProgram);
                f = fm.getFunctionContaining(addr);
            }
            if (f == null) { sig.println(a + " NOFUNC"); continue; }
            DecompileResults r = decomp.decompileFunction(f, 180, new ConsoleTaskMonitor());
            if (r == null || !r.decompileCompleted()) { sig.println(a + " DECOMPFAIL " + (r == null ? "" : r.getErrorMessage())); continue; }
            sig.println(a + " " + f.getName() + " size=" + f.getBody().getNumAddresses() + " cc=" + f.getCallingConventionName() + " proto=" + f.getPrototypeString(false, false));
            try (PrintWriter w = new PrintWriter(new FileWriter(new File(out, a + ".c")))) {
                w.print(r.getDecompiledFunction().getC());
            }
        }
        sig.close();
    }
}
