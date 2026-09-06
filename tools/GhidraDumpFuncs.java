// Headless: dump every function as va,size,name to <out_file>. -postScript GhidraDumpFuncs.java <out_file>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;
public class GhidraDumpFuncs extends GhidraScript {
    @Override public void run() throws Exception {
        String out = getScriptArgs()[0];
        PrintWriter w = new PrintWriter(new FileWriter(out));
        w.println("va,size,name");
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext()) {
            Function f = it.next();
            long va = f.getEntryPoint().getOffset();
            long sz = f.getBody().getNumAddresses();
            w.println(String.format("0x%08x,%d,%s", va, sz, f.getName()));
        }
        w.close();
    }
}
