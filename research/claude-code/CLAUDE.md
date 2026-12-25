# Instructions for Claude sessions working in `research/claude-code/`

## Permanent backup rules (owner, 2026-12-25)

Owner's rules, verbatim:

* 每 30 分鐘的有效研究時間，於最近的安全 checkpoint 同步一次 Google Drive。
* 每次重大實驗完成後立即備份。
* 每次取得新定理或重要證明後立即備份。
* 在 context compaction、工作階段結束或額度即將耗盡前，優先保存研究狀態。
* 每次備份使用獨立版本，不覆蓋歷史 checkpoint。
* 驗證上傳成功及檔案完整性。
* Google Drive 備份與 GitHub 同步並行，不互相取代。
* 不建立新的 repository 或重複工作區。
* 不因等待其他研究代理而阻塞備份。

### Where backups go

Google Drive workspace "Rubik Phase II — Unified Research Center":

| Folder | Drive id | Contents |
|---|---|---|
| 02_CLAUDE | `12vK8XsIn_IkgP1se4CR-2POGmKvrl2li` | one new subfolder per backup, `CLAUDE_BACKUP_NNN_<date>` |
| 05_CHECKPOINTS | `1ko8JNVp4m2-l4GhVwcGl6cM6ivgqmofP` | `CLAUDE_CHECKPOINT_NNN.md` |
| 06_DISCUSSION | `180FPSucfjyVtgnMlF2rhOYOHMMIeMC9n` | peer notes only |

### What a full backup contains

Each backup subfolder holds:

* `CLAUDE_CURRENT_STATE.md`, `CLAUDE_RESEARCH_HISTORY.md`, `CLAUDE_ACTIVE_HYPOTHESES.md`,
  `CLAUDE_NEXT_TASKS.md` and `CLAUDE_BACKUP_MANIFEST.md`.
* A `.tar.gz` with:
  * research source, experiment programs, results, logs, proofs and counterexamples;
  * uncommitted work and unsynced Colab data.
* A Git bundle of this repository and of the formal repository.
* `SHA256SUMS.txt`.

The manifest records, for every uploaded file, its size, SHA-256 and Git commit.

### How to back up

* Upload files unchanged (`disableConversionToGoogleType`). Use a file reference, so the bytes do
  not pass through the conversation.
* Verify every upload: the file size reported by Drive, and the download hash for text files.
* Never back up API tokens, OAuth credentials, SSH private keys or other secrets. Scan the file
  list before archiving.
* Never describe a candidate result as a proven theorem. Checkpoints keep these categories apart:
  * Lean-kernel-verified results;
  * exact computations;
  * unformalised proofs;
  * conjectures and heuristics;
  * excluded directions.
* Never overwrite or update an earlier backup or checkpoint in place. Each backup is a new
  subfolder, and each checkpoint gets a new number.
* A backup task does not merge PRs, publish releases or advance the research.

## Other standing rules

The authoritative state is in `CURRENT_STATE.md`, `PROOF_LEDGER.md`, `OPEN_PROBLEMS.md` and the
latest file in `checkpoints/`. Continue from there rather than restarting completed work.
