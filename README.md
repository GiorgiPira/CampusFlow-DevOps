# CampusFlow – University Event Budget Simulator

**Author:** Giorgi Piranishvili  
**Course:** Software Development and Operations

## Project description

For my project, I decided to create CampusFlow, an application that helps students and event organizers estimate the revenue, expenses and profit of an event. It also calculates break-even attendance, the minimum ticket price and financial risk based on different attendance scenarios. In this project, I used C, Git, Docker, Kubernetes, GitHub Actions, Python, Bash, HTML, CSS and JavaScript.

## Personal motivation and development

The idea comes from my experience in the student parliament, where I helped organize different student events. We had to think about how many people would attend, how much tickets should cost and how much we could spend. I wanted to create an application that would make this process easier.

As I am from Georgia and currently studying in Germany, I wanted to add something personal to my project. Georgia has been working towards joining the European Union for many years. For me, as for many Georgians, the euro is not just a currency. It is also a symbol of European unity, strength and freedom. This is why I added the option to display the financial results in both euros (EUR) and Georgian lari (GEL).

While working on this project, I learned how to connect my C program to a website, run it inside Docker and automate the testing process.

## Application overview

```mermaid
flowchart TD
    A[Website: HTML and JavaScript] -->|Event parameters| B[Python server]
    B -->|docker run| C[Docker container]
    C --> D[C financial simulator]
    D -->|Forecast| B
    B -->|Results| A
    A --> E[EUR or GEL display]
    F[Kubernetes Jobs and CronJob] --> C
    G[GitHub Actions] --> H[Build, test and publish]
    H --> C
    H --> I[GitHub Container Registry]
```

The Python server takes the values entered on the website and runs my C program inside Docker. I use Kubernetes to run the same program with different parameters and to schedule forecasts automatically.

## Parameters and example calculations

| Parameter | Example |
|---|---:|
| Registered attendees | 80 |
| Ticket price | EUR 10 |
| Sponsorship | EUR 200 |
| Fixed expenses | EUR 300 |
| Food cost per attendee | EUR 5 |
| No-show rate | 10% |

| Calculation | Formula or method | Result |
|---|---|---:|
| Expected attendance | Round down `80 × (1 − 0.10)` | 72 |
| Revenue | `72 × 10 + 200` | EUR 920 |
| Expenses | `300 + 72 × 5` | EUR 660 |
| Profit | `920 − 660` | EUR 260 |
| Profit margin | `260 / 920 × 100` | 28.26% |
| Break-even attendance | First attendance with non-negative profit | 20 |
| Minimum ticket price | `(660 − 200) / 72`, rounded up to cents | EUR 6.39 |

The program marks the risk as HIGH if the event is expected to make a loss. If increasing the no-show rate by 20 percentage points makes the event unprofitable, the risk is MODERATE. Otherwise, it is LOW. I also added five attendance scenarios to compare the effect of changes in the no-show rate (−20, −10, 0, +10 and +20 percentage points, within the range of 0–100%).

## Repository structure

```text
CampusFlow-DevOps/
├── .github/workflows/
│   ├── ci.yml
│   └── ci-website.yml
├── .gitattributes
├── .gitignore
├── campusflow.c
├── Dockerfile
├── Job.yaml
├── CronJob.yaml
├── index.html
├── server.py
├── test.sh
├── test-web.sh
└── README.md
```

## Setup – required software

Install [Git](https://git-scm.com/downloads), [GCC (MSYS2 on Windows)](https://www.msys2.org/), [Docker Desktop](https://www.docker.com/products/docker-desktop/), [kubectl](https://kubernetes.io/docs/tasks/tools/), [Minikube](https://minikube.sigs.k8s.io/docs/start/) and [Python 3](https://www.python.org/downloads/). Visual Studio Code is optional. Start Docker Desktop before running the examples. Use PowerShell for Windows commands and Git Bash for shell scripts.

## Level 0 – Git

I used Git to track changes throughout the development of my project. To clone the repository and check its configuration:

```powershell
git clone https://github.com/GiorgiPira/CampusFlow-DevOps.git
cd CampusFlow-DevOps
git status
git remote -v
```

I added `.gitignore` to exclude unnecessary generated files and `.gitattributes` to keep Bash scripts in LF format so that they work on Linux. For example, to commit and push changes to the README:

```powershell
git add README.md
git commit -m "Update documentation"
git push origin main
```

## Level 1 – C program and Docker

**Required files:** `campusflow.c`, `Dockerfile`, `test.sh`.

1. Compile and run the C program locally (optional):

   ```powershell
   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror campusflow.c -o campusflow.exe -lm
   .\campusflow.exe 80 10 200 300 5 10
   .\campusflow.exe --test
   ```

2. Build the Docker image. I used a multi-stage Dockerfile to compile and test my C program with GCC. The compiled program is then copied into a smaller Debian image and runs as a non-root user.

   ```powershell
   docker build -t campusflow:1.0 .
   docker images campusflow:1.0
   ```

3. Run a forecast. Expected profit: EUR 260.00. The `--rm` option removes the container after execution.

   ```powershell
   docker run --rm campusflow:1.0 80 10 200 300 5 10
   ```

4. Test incorrect input. A negative ticket price produces an error message and exit code 1.

   ```powershell
   docker run --rm campusflow:1.0 80 -10 200 300 5 10
   $LASTEXITCODE
   ```

5. Run the 18 built-in C tests and, in Git Bash, the 15 Docker command-line tests:

   ```powershell
   docker run --rm campusflow:1.0 --test
   ```

   ```bash
   bash test.sh
   ```

## Level 2 – Minikube and Kubernetes

**Required files:** `campusflow.c`, `Dockerfile`, `Job.yaml`, `CronJob.yaml`.

1. Start Minikube and load the Docker image. Minikube has separate image storage, and the manifests use `imagePullPolicy: Never`.

   ```powershell
   minikube start --driver=docker
   kubectl config use-context minikube
   kubectl get nodes
   minikube image load campusflow:1.0
   ```

2. Run the standard and stress Jobs. Each executes the same image in a separate pod with different no-show rates.

   ```powershell
   kubectl apply -f Job.yaml
   kubectl wait --for=condition=complete job/campusflow-job job/campusflow-stress --timeout=120s
   kubectl get jobs
   kubectl get pods
   kubectl logs job/campusflow-job
   kubectl logs job/campusflow-stress
   ```

   | Result | Standard Job | Stress Job |
   |---|---:|---:|
   | No-show rate | 10% | 40% |
   | Expected attendance | 72 | 48 |
   | Revenue | EUR 920 | EUR 680 |
   | Expenses | EUR 660 | EUR 540 |
   | Profit | EUR 260 | EUR 140 |

3. Run the CronJob. The schedule `*/5 * * * *` creates a forecast every five minutes. `concurrencyPolicy: Forbid` prevents overlapping scheduled runs.

   ```powershell
   kubectl apply -f CronJob.yaml
   kubectl get cronjobs
   kubectl create job campusflow-manual --from=cronjob/campusflow-cron
   kubectl wait --for=condition=complete job/campusflow-manual --timeout=120s
   kubectl logs job/campusflow-manual
   kubectl get jobs
   ```

   The manual Job runs the standard forecast without waiting for the schedule. During my local testing, both the Jobs and the automatically scheduled Jobs completed successfully.

4. Clean up the project resources when finished:

   ```powershell
   kubectl delete -f CronJob.yaml -f Job.yaml --ignore-not-found
   kubectl delete job campusflow-manual --ignore-not-found
   ```

   If changing the arguments in an existing Job, delete it before applying the updated YAML.

## Level 3 – GitHub Actions

The main workflow, `.github/workflows/ci.yml`, runs on pushes and pull requests targeting `main` and can be triggered manually.

```mermaid
flowchart LR
    A[GitHub push or pull request] --> B[lint]
    B --> C[build-and-test]
    C --> D[kubernetes-test]
    D --> E[publish on main]
    C -. build-output .-> D
    C -. build-output .-> E
```

| Job | Purpose |
|---|---|
| `lint` | Check C, Python and Bash syntax |
| `build-and-test` | Build Docker, run tests and upload the image and test results |
| `kubernetes-test` | Create a Kind cluster and test the Jobs and CronJob template |
| `publish` | Publish the tested image to GitHub Container Registry on main-branch runs |

Open the [Actions tab](https://github.com/GiorgiPira/CampusFlow-DevOps/actions) to inspect the four Jobs. Download the `build-output` artifact and open `test-results.txt`. The artifact also carries `campusflow.tar`, so later Jobs reuse the tested image.

During development, all four Jobs in my main CI workflow passed. If the package permissions allow it, the published image can be downloaded using:

```powershell
docker pull ghcr.io/giorgipira/campusflow-devops:1.0
docker run --rm ghcr.io/giorgipira/campusflow-devops:1.0 80 10 200 300 5 10
```

## Level 4 – Website

**Required files:** `campusflow.c`, `Dockerfile`, `index.html`, `server.py`, `test-web.sh`, `.github/workflows/ci-website.yml`.

1. Build the image and start the Python server:

   ```powershell
   docker build -t campusflow:1.0 .
   python server.py
   ```

2. Open [http://localhost:8000](http://localhost:8000). Enter the six example parameters and calculate the forecast. The result should match the Docker output: EUR 260 profit. JavaScript sends the inputs through HTTP and displays the forecast and attendance scenarios.

3. Switch the display currency to GEL and enter a manual exchange rate. For example, using an illustrative rate of 3.20 GEL per EUR:

   | Result | EUR | GEL |
   |---|---:|---:|
   | Revenue | 920.00 | 2,944.00 |
   | Expenses | 660.00 | 2,112.00 |
   | Profit | 260.00 | 832.00 |
   | Minimum ticket price | 6.39 | 20.45 |

   The inputs and all calculations in the C program are still in EUR. JavaScript keeps the original values and converts the displayed results, including the attendance scenarios. The exchange rate is entered manually.

4. Keep the Python server running and open a separate Git Bash terminal:

   ```bash
   bash test-web.sh
   ```

   The script checks valid calculations, rejected inputs and HTTP responses. The separate [CampusFlow Website CI](https://github.com/GiorgiPira/CampusFlow-DevOps/actions/workflows/ci-website.yml) workflow builds the image, starts the server and runs these tests automatically. Stop the local server with Ctrl+C when finished.

## Testing summary

| Testing layer | Cases | Coverage |
|---|---:|---|
| C unit tests | 18 | Financial formulas, risk and input validation |
| Docker/Bash tests | 15 | Valid and invalid arguments, output and exit codes |
| Website/Bash tests | 11 | HTTP responses, calculation endpoint and invalid inputs |
| **Total** | **44** | |

When I tested my C program, all 18 tests passed. I also successfully tested the Docker Bash script, the Kubernetes forecasts and the main CI workflow. I tested the website and the EUR/GEL conversion manually in my browser. To check the HTTP tests, run `test-web.sh`. The latest workflow results can be found in the Actions tab.

## Common problems

| Problem | Solution |
|---|---|
| Docker is not running | Start Docker Desktop. |
| Bash fails in PowerShell | Use Git Bash in VS Code. |
| Kubernetes cannot find the image | Run `minikube image load campusflow:1.0`. |
| Website says `Failed to fetch` | Start `server.py` and open localhost instead of the HTML file directly. |
| Port 8000 is occupied | Stop older CampusFlow server instances. |

## Limitations

The results of CampusFlow are estimates, as the actual attendance and expenses of an event can change. The risk calculation only checks a fixed increase in the no-show rate. Some scenarios can repeat when the no-show rate reaches 0% or 100%. The currency conversion uses a manual exchange rate, and the website runs locally.

## AI usage

I used AI during the initial brainstorming stage of the project. After explaining my idea for a university event budget simulator, I asked for suggestions on mathematical formulas and financial calculations that the application could include. I then discussed the idea with Professor Mariana Macedo, who approved it, and started developing the project.

Before this course, I had no practical experience with HTML, CSS or JavaScript. Although Professor Macedo provided example projects containing these technologies throughout the semester, I was still unfamiliar with writing them myself. Following her advice, I used AI as a learning resource to find relevant tutorials, documentation, explanations and examples. I also used implementation suggestions to understand and adapt parts of the project, which I then tested.

Since this was my first time writing a README file for a project, I shared my original draft with AI and asked for help organizing it in a style similar to Professor Macedo's Expo project. I also requested diagrams to visualize my project's architecture and workflow.

My main source of inspiration throughout development was Professor Macedo's example project, together with the technical references listed in this README. I used AI following the guidelines outlined in the professor's project presentation.

## Works Cited

Bootstrap. getbootstrap.com/docs/5.3/forms/select/.

"CronJob." *Kubernetes*, 7 Jan. 2025, kubernetes.io/docs/concepts/workloads/controllers/cron-jobs/.

*Developer Mozilla*, developer.mozilla.org/en-US/docs/Web/API/HTMLElement/dataset.

Macedo, Mariana. *Expo Lecture Project.* GitHub, github.com/HABITS-Lab-MMacedo/HarderExponentialCalculation_DockerKubernetesGitActionsJenkins.

"Multi-stage builds." *Docker*, docs.docker.com/build/building/multi-stage/.

Peter Jausovec. "Kubernetes tutorial for beginners 2: Kubernetes Services, Ingress, Jobs and CronJobs." *YouTube*, www.youtube.com/watch?v=ef6UJ5Pa3Dw.

SAAD Qureshi Official. "How to Connect to Docker Container from VScode | Docker in VSCode." *YouTube*, www.youtube.com/watch?v=vhHwUYiLfUw.

"Store and share data with workflow artifacts." *GitHub Docs*, docs.github.com/en/actions/tutorials/store-and-share-data.

TechWorld with Nana. "Docker Crash Course for Absolute Beginners [NEW]." *YouTube*, www.youtube.com/watch?v=pg19Z8LL06w&t=3630s.