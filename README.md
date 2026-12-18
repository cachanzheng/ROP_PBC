# Region of Operation Assignment via Passivity-Based Control (ROP-PBC)

This repository contains the source code, experimental data, MATLAB scripts, and interactive visualizations associated with the paper **"Region of Operation Assignment via Passivity-Based Control."**

The repository aims to facilitate the reproducibility of the experimental results and the implementation and understanding of the proposed control methodology.

## Repository structure

- **`Arduino_CODE/`**: Arduino source codes used for the experimental implementation of the proposed ROP-based controller and the conventional PI controller considered as a benchmark.

- **`Experimental_Data/`**: Experimental data collected from the permanent magnet DC motor test bench, including speed regulation and control input measurements.

- **`ROP_gains.m`**: MATLAB script for computing the controller gains according to the desired operating point and the prescribed region of operation (ROP).

- **`u_function_plot.html`**: Interactive visualization of the control effort obtained exclusively via energy shaping, allowing users to explore the influence of the controller parameters on the saturation bounds and nonlinear transition characteristics.

- **`u_damping_plot.html`**: Interactive visualization of the control effort incorporating both energy shaping and damping injection, illustrating the influence of the additional damping term and the challenges associated with preserving the prescribed ROP.

## Experimental setup

The proposed control methodology is experimentally validated using the following equipment:

- FESTO DC motor module (Model 8213).
- TorqueMaster MH3528-640A permanent magnet DC motor.
- Arduino Uno microcontroller.
- FESTO IGBT-based power stage (Model 8857).
- 24 V DC power supply.

The experimental validation considers motor speed regulation subject to a prescribed region of operation for the armature voltage. The performance of the proposed controller is compared with that of a conventional PI controller.

## Software requirements

- MATLAB
- Arduino IDE
- A modern web browser for the interactive HTML visualizations.

## AI assistance and disclaimer

The MATLAB script and Arduino source codes were developed with the assistance of ChatGPT (OpenAI), whereas the interactive HTML visualizations were developed with the assistance of Claude (Anthropic).

These AI tools were used to support code development and the creation of interactive visualizations. The theoretical formulation, controller design, experimental implementation, and interpretation of the results remain the responsibility of the authors.

The interactive visualizations are intended for illustrative and educational purposes and should not be regarded as a substitute for formal mathematical analysis or experimental validation.

## Authors

- **Carmen Chan Zheng** — carmen.chan@ucr.ac.cr
- **Adolfo Fallas** — adolfo.fallas@ucr.ac.cr
- **Pablo Borja** — pablo.borja@it.uu.se

## Citation

If you use the code or experimental data provided in this repository, please cite the associated research paper. The bibliographic information will be included upon publication.
