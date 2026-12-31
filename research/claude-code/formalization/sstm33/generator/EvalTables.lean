import Rubik4x4.Q5103Core
open Rubik4x4 Rubik4x4.KernelSSQTM38
#eval (List.finRange 3).map fun a => (List.finRange 7).map fun c => (genCPos a c).val
#eval (List.finRange 3).map fun a => (List.finRange 7).map fun c => (genCOri a c).val
#eval (List.range 5).map fun c => (List.range 4).map fun k => blockCount Metric.SSTM c k
#eval (List.range 5).map fun c => (List.range 4).map fun k => blockCount Metric.SSQTM c k
#eval (List.range 5).map fun c => (List.range 4).map fun k => blockCount Metric.BTM c k
#eval (List.finRange 3).map fun a => (List.range 729).map fun t => (stepTw5103 a ⟨t % 729, Nat.mod_lt _ (by omega)⟩).val
#eval q0_5103
