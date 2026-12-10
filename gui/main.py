import subprocess
import tkinter as tk
from tkinter import ttk, messagebox
from pathlib import Path
import random

ROOT = Path(__file__).resolve().parents[1]
CANDIDATES = [ROOT / "cpp" / "build" / "Release" / "disk_engine.exe",
              ROOT / "cpp" / "build" / "disk_engine.exe",
              ROOT / "cpp" / "build" / "disk_engine"]

class DiskSchedulerGUI:
    def __init__(self, root):
        self.root = root
        root.title("Concurrent Disk I/O Scheduler — Python GUI / C++ Engine")
        root.geometry("1120x760")
        self.requests = []
        self.next_id = 1
        self.algorithm = tk.StringVar(value="SSTF")
        self.head = tk.IntVar(value=50)
        self.cylinders = tk.IntVar(value=200)
        self._build()

    def _build(self):
        top = ttk.Frame(self.root, padding=10); top.pack(fill="x")
        ttk.Label(top, text="Algorithm").pack(side="left")
        ttk.Combobox(top, textvariable=self.algorithm,
                     values=["FCFS","SSTF","SCAN","C-SCAN","Priority","EDF","Hybrid"],
                     state="readonly", width=12).pack(side="left", padx=6)
        ttk.Label(top, text="Initial head").pack(side="left")
        ttk.Spinbox(top, from_=0, to=9999, textvariable=self.head, width=7).pack(side="left", padx=5)
        ttk.Label(top, text="Cylinders").pack(side="left")
        ttk.Spinbox(top, from_=2, to=10000, textvariable=self.cylinders, width=7).pack(side="left", padx=5)
        ttk.Button(top, text="Generate 10", command=self.generate).pack(side="left", padx=6)
        ttk.Button(top, text="Add request", command=self.add_dialog).pack(side="left", padx=6)
        ttk.Button(top, text="Clear", command=self.clear).pack(side="left", padx=6)
        ttk.Button(top, text="Run C++ simulation", command=self.run).pack(side="left", padx=6)

        ttk.Label(self.root, text="Input workload", font=("Segoe UI", 11, "bold")).pack(anchor="w", padx=12)
        cols=("id","process","cylinder","arrival","priority","deadline","operation")
        self.input_table=ttk.Treeview(self.root, columns=cols, show="headings", height=8)
        for c in cols:
            self.input_table.heading(c,text=c.title()); self.input_table.column(c,width=105,anchor="center")
        self.input_table.pack(fill="x", padx=12, pady=5)

        ttk.Label(self.root, text="C++ engine execution results", font=("Segoe UI", 11, "bold")).pack(anchor="w", padx=12, pady=(8,0))
        rcols=("id","process","cylinder","start","finish","wait","seek","cache","state")
        self.result_table=ttk.Treeview(self.root, columns=rcols, show="headings", height=11)
        for c in rcols:
            self.result_table.heading(c,text=c.title()); self.result_table.column(c,width=105,anchor="center")
        self.result_table.pack(fill="both", expand=True, padx=12, pady=5)

        self.metrics=tk.StringVar(value="Metrics will appear after running the C++ engine.")
        ttk.Label(self.root,textvariable=self.metrics,wraplength=1080,justify="left",
                  font=("Segoe UI",10,"bold")).pack(fill="x", padx=12, pady=12)
        self.status=tk.StringVar(value="Build C++ engine with CMake, then run this GUI.")
        ttk.Label(self.root,textvariable=self.status,foreground="#245a91").pack(anchor="w", padx=12, pady=(0,10))

    def refresh(self):
        for item in self.input_table.get_children(): self.input_table.delete(item)
        for r in self.requests:
            self.input_table.insert("", "end", values=(r["id"],r["process"],r["cylinder"],r["arrival"],r["priority"],r["deadline"],r["operation"]))

    def generate(self):
        try: n=int(10)
        except ValueError: return
        max_c=max(2,int(self.cylinders.get()))
        for i in range(n):
            self.requests.append({"id":self.next_id,"process":i%5+1,"cylinder":random.randrange(max_c),
                                  "arrival":round(i*0.1,2),"priority":random.randint(1,5),
                                  "deadline":round(15+i*2,2),"operation":random.choice(["READ","WRITE"])})
            self.next_id+=1
        self.refresh()

    def add_dialog(self):
        win=tk.Toplevel(self.root); win.title("Add disk request"); win.transient(self.root); win.grab_set()
        fields={}
        defaults={"process":"1","cylinder":"100","arrival":"0","priority":"3","deadline":"30"}
        for i,(name,value) in enumerate(defaults.items()):
            ttk.Label(win,text=name.title()).grid(row=i,column=0,padx=8,pady=5,sticky="w")
            e=ttk.Entry(win); e.insert(0,value); e.grid(row=i,column=1,padx=8,pady=5); fields[name]=e
        op=tk.StringVar(value="READ")
        ttk.Label(win,text="Operation").grid(row=5,column=0,padx=8,pady=5)
        ttk.Combobox(win,textvariable=op,values=["READ","WRITE"],state="readonly").grid(row=5,column=1)
        def save():
            try:
                r={"id":self.next_id,"process":int(fields["process"].get()),"cylinder":int(fields["cylinder"].get()),
                   "arrival":float(fields["arrival"].get()),"priority":int(fields["priority"].get()),
                   "deadline":float(fields["deadline"].get()),"operation":op.get()}
                if r["cylinder"]<0 or r["cylinder"]>=int(self.cylinders.get()): raise ValueError("Cylinder is outside configured range.")
                if r["process"]<0 or r["priority"]<1: raise ValueError("Process must be non-negative and priority at least 1.")
                self.requests.append(r); self.next_id+=1; self.refresh(); win.destroy()
            except Exception as exc: messagebox.showerror("Invalid request",str(exc),parent=win)
        ttk.Button(win,text="Add",command=save).grid(row=6,column=0,columnspan=2,pady=10)

    def clear(self):
        self.requests=[]; self.next_id=1; self.refresh()
        for item in self.result_table.get_children(): self.result_table.delete(item)
        self.metrics.set("Metrics will appear after running the C++ engine.")

    def run(self):
        exe=next((p for p in CANDIDATES if p.exists()),None)
        if exe is None:
            messagebox.showerror("C++ engine not built",
                "Build the engine first:\ncmake -S cpp -B cpp/build\ncmake --build cpp/build")
            return
        if not self.requests:
            messagebox.showwarning("No requests","Generate or add at least one request."); return
        if len({r["id"] for r in self.requests}) != len(self.requests):
            messagebox.showerror("Invalid workload","Request IDs must be unique."); return
        if any(r["cylinder"]<0 or r["cylinder"]>=int(self.cylinders.get()) for r in self.requests):
            messagebox.showerror("Invalid workload","A request cylinder is outside the configured range."); return
        lines=[f"RUN|{self.algorithm.get()}|{int(self.head.get())}|{int(self.cylinders.get())}|20|8"]
        for r in self.requests:
            lines.append("REQ|{}|{}|{}|{}|{}|{}|{}".format(
                r["id"],r["process"],r["cylinder"],r["arrival"],r["priority"],r["deadline"],r["operation"]))
        try:
            proc=subprocess.run([str(exe)],input="\n".join(lines)+"\n",text=True,
                                capture_output=True,cwd=str(ROOT),timeout=30)
            if proc.returncode != 0: raise RuntimeError(proc.stderr or proc.stdout or "Engine returned an error.")
            for item in self.result_table.get_children(): self.result_table.delete(item)
            metric=None
            for line in proc.stdout.splitlines():
                p=line.split("|")
                if p[0]=="ROW" and len(p)>=10:
                    self.result_table.insert("","end",values=(p[1],p[2],p[3],f"{float(p[4]):.2f}",
                        f"{float(p[5]):.2f}",f"{float(p[6]):.2f}",p[7],"HIT" if p[8]=="1" else "MISS",p[9]))
                elif p[0]=="METRIC": metric=p
            if metric:
                self.metrics.set(
                    f"Completed: {metric[1]}   Total seek distance: {metric[2]}   "
                    f"Average wait: {float(metric[3]):.2f}   Average turnaround: {float(metric[4]):.2f}   "
                    f"Throughput: {float(metric[5]):.2f} req/unit   Deadline misses: {metric[6]}   "
                    f"Cache hit ratio: {metric[7]}/{metric[8]}   Interrupt events: {metric[9]}")
            self.status.set(f"Completed using C++ engine: {exe.name}")
        except Exception as exc:
            messagebox.showerror("Simulation failed",str(exc)); self.status.set("Simulation failed.")

if __name__ == "__main__":
    app=tk.Tk(); DiskSchedulerGUI(app); app.mainloop()
