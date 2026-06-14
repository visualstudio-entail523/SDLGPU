# setup-libs.ps1

# Define the lib directory path
$libDir = "lib"

# Function to check if a directory exists
function Test-DirectoryExists {
    param (
        [string]$Path
    )
    return Test-Path -Path $Path -PathType Container
}

# Function to check if git is installed
function Test-GitInstalled {
    $git = Get-Command git -ErrorAction SilentlyContinue
    if (-not $git) {
        Write-Error "Git is not installed or not found in PATH. Please install Git."
        exit 1
    }
}

# Check if git is installed
Test-GitInstalled

# Check if lib directory exists, create if it doesn't
if (-not (Test-DirectoryExists -Path $libDir)) {
    Write-Host "Creating directory: $libDir"
    New-Item -Path $libDir -ItemType Directory | Out-Null
} else {
    Write-Host "Directory $libDir already exists"
}

# Change to lib directory
Set-Location -Path $libDir

# Define repositories and their URLs
$repos = @{
    "SDL_image" = "https://github.com/libsdl-org/SDL_image.git"
    "SDL_mixer" = "https://github.com/libsdl-org/SDL_mixer.git"
}

# Process each repository
foreach ($repo in $repos.GetEnumerator()) {
    $repoName = $repo.Key
    $repoUrl = $repo.Value
    $repoDir = $repoName

    if (Test-DirectoryExists -Path $repoDir) {
        Write-Host "$repoName directory exists. Updating with git pull..."
        Set-Location -Path $repoDir
        # Pull the latest changes, including submodules
        git pull
        git submodule update --init --recursive
    } else {
        Write-Host "$repoName directory does not exist. Cloning..."
        # Clone the repository with submodules
		if ($repoName -eq "SDL_image") {
			git clone -b release-3.2.4 --recurse-submodules $repoUrl $repoDir
		} elseif ($repoName -eq "SDL_mixer") {
			git clone -b main --recurse-submodules $repoUrl $repoDir
		} else {
			git clone --recurse-submodules $repoUrl $repoDir
		}
    }
}

Write-Host "Library setup complete!"