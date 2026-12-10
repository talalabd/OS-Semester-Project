# GitHub team workflow

Repository owner/team lead creates `main`, invites the other two collaborators, and merges pull requests.

Suggested branches:
- `feature/abdul-rehman`
- `feature/talal-abdullah`
- `feature/muhammad-bin-riaz`

Each member works mainly inside their own `team_work/<member>/` folder.

```bash
git switch -c feature/your-name
git add team_work/your_folder/
git commit -m "Implement assigned OS modules"
git push -u origin feature/your-branch
```

On GitHub, open a Pull Request with **base: main** and **compare: your feature branch**. The team lead reviews and merges it.

Before starting new work after a merge:
```bash
git switch main
git pull origin main
git switch feature/your-branch
git merge main
```

Avoid editing another member's files without coordination. Integration files (`cpp/src/main.cpp`, `gui/main.py`, and `cpp/CMakeLists.txt`) should be changed only through team coordination.
