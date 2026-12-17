# CampusFlow – University Event Budget Simulator
**Author:** Giorgi Piranishvili  

## Project Description
For my project, I decided to create CampusFlow, an application that helps students and event organizers calculate the expected revenue, expenses and profit of an event. I will use C, Docker, Kubernetes, GitHub Actions, Python, Bash and HTML to implement the concepts we learned throughout the semester.

## Personal Motivation
My inspiration comes from my experience in the student parliament, where I participated in organizing different student events. Calculating expenses, ticket prices and expected attendance was an important part of organizing these events. Therefore, I decided to create an application that would make this process easier.

## Application Parameters
| Parameter | Example |
|---|---:|
| Registered attendees | 80 |
| Ticket price | EUR 10 |
| Sponsorship | EUR 200 |
| Fixed expenses | EUR 300 |
| Food cost per attendee | EUR 5 |
| No-show rate | 10% |

## Calculations
My C program will calculate the following results:

- Expected attendance
- Total revenue
- Total expenses
- Expected profit or loss
- Profit margin
- Break-even attendance
- Minimum ticket price
- Financial risk
- Different attendance scenarios

For the example above, I expect the following results:

| Calculation | Expected result |
|---|---:|
| Expected attendance | 72 |
| Revenue | EUR 920 |
| Expenses | EUR 660 |
| Profit | EUR 260 |
| Profit margin | 28.26% |
| Break-even attendance | 20 |
| Minimum ticket price | EUR 6.39 |

## Repository Structure
```text
CampusFlow-DevOps/
├── .github/
│   └── workflows/
│       ├── ci.yml
│       └── ci-website.yml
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

## Level 0 – Git
I have created my GitHub repository and connected it to Visual Studio Code. Throughout the development process, I will commit and push my changes after completing and testing different components.

```powershell
git status
git remote -v
git add README.md
git commit -m "Update README"
git push origin main
```

I will use `.gitignore` to exclude unnecessary files and use branches and pull requests when developing different features.

## Level 1 – C Program
I will create `campusflow.c`, which will contain the main financial calculations, input validation, scenario simulations and unit tests.

To compile my program:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror campusflow.c -o campusflow.exe -lm
```

To execute the program:

```powershell
.\campusflow.exe 80 10 200 300 5 10
```

The expected profit is EUR 260.

To execute the unit tests:

```powershell
.\campusflow.exe --test
```

## Level 2 – Docker
I will create a Dockerfile to compile and run my C program inside a container. I will use a multi-stage build to reduce the size of the final image.

1. Build the image:

```powershell
docker build -t campusflow:1.0 .
```

2. Execute the program:

```powershell
docker run --rm campusflow:1.0 80 10 200 300 5 10
```

3. Run the unit tests:

```powershell
docker run --rm campusflow:1.0 --test
```

4. Test incorrect input:

```powershell
docker run --rm campusflow:1.0 80 -10 200 300 5 10
```

The program should reject the negative ticket price.

5. Check the image:

```powershell
docker images campusflow:1.0
```

6. Run the Bash tests:

```bash
bash test.sh
```

## Level 3 – Kubernetes
I will use Kubernetes Jobs and CronJobs to execute my application and schedule financial forecasts automatically.

### Minikube
```powershell
minikube start --driver=docker
kubectl get nodes
minikube image load campusflow:1.0
```

### Job
I will create `Job.yaml` to execute my Docker container using predefined parameters.

```powershell
kubectl apply -f Job.yaml
kubectl get jobs
kubectl get pods
kubectl logs job/campusflow-job
```

I will also configure another Job with a different no-show rate to demonstrate multiple pods.

### CronJob
I will create `CronJob.yaml` to execute financial forecasts automatically according to a schedule.

```powershell
kubectl apply -f CronJob.yaml
kubectl get cronjobs
kubectl create job campusflow-manual --from=cronjob/campusflow-cron
kubectl logs job/campusflow-manual
```

After testing, I will remove the Kubernetes resources.

```powershell
kubectl delete -f CronJob.yaml -f Job.yaml
kubectl delete job campusflow-manual --ignore-not-found
```

## Level 4 – GitHub Actions
I will create `.github/workflows/ci.yml` to automate the building and testing process.

My pipeline will include:

- Linting and compilation
- C unit testing
- Docker building and testing
- Kubernetes testing
- Docker image publishing

After pushing my changes, I will check the Actions section on GitHub and fix any errors that occur.

## Level 5 – Website
I will create an interactive website where users can enter their event parameters and receive financial results without using the terminal.

The website will communicate with a Python server, which will execute my Docker container. All financial calculations will be performed by the C program.

Required files:

- `index.html`
- `server.py`
- `test-web.sh`
- `.github/workflows/ci-website.yml`

To start the website:

```powershell
docker build -t campusflow:1.0 .
python server.py
```

Open the website at:

http://localhost:8000

To test the website, I will keep the server running and execute the following command in another Bash terminal:

```bash
bash test-web.sh
```

I will also create a separate GitHub Actions workflow to automate website testing.

## Testing
I will implement at least five C unit tests and five Bash tests to make sure that my application works correctly.

| Test | Expected result |
|---|---|
| Profitable event | Positive profit |
| Unprofitable event | Negative profit |
| Break-even event | Zero profit |
| Negative ticket price | Input rejected |
| Invalid text input | Input rejected |
| 100% no-show rate | Zero attendance |
| Missing parameters | Error message |
| Zero revenue | Undefined profit margin |

## Required Software
- Visual Studio Code
- Git
- GCC
- Docker Desktop
- Kubernetes
- Minikube
- Python
- Bash

## Limitations
The application will provide financial forecasts based on the parameters entered by the user. The actual financial results of an event may be different because attendance and expenses can change.

## Development Status
I will update this README throughout the development process and record the actual testing results once each component is implemented and verified.

## References and AI Usage
I used the Expo project from our lectures as a reference. I also used ChatGPT to assist with project planning, coding and documentation. I will review, adapt and test the implementation throughout development.
