We developed two interactive HTML files to visualize the control effort of the proposed ROP-PBC methodology with and without additional damping injection. These tools allow users to explore the influence of the control parameters on the input signal, particularly its saturation bounds, nonlinear transition characteristics, and compliance with the prescribed region of operation (ROP).

- **`u_function_plot.html`:** Illustrates the control input obtained exclusively via energy shaping. Users can explore how the selection of controller parameters influences the shape of the control law, including asymmetric saturation bounds and the smoothness of the nonlinear transitions.
- **`u_damping_plot.html`:** Illustrates the control input incorporating both energy shaping and damping injection. This visualization provides insight into how the additional damping term influences the resulting control effort and illustrates the challenges associated with preserving the prescribed ROP when damping injection is introduced.

## How to use

1. Download the desired HTML file from this repository.
2. Open the file directly in a web browser (e.g., Google Chrome, Mozilla Firefox, Microsoft Edge, or Safari).
3. Adjust the controller parameters using the interactive interface and observe their influence on the control input signal and its operating bounds.

No additional software installation is required beyond a web browser.

## Disclaimer

These interactive HTML visualizations were developed with the assistance of Claude, an AI tool developed by Anthropic. They are intended for illustrative and educational purposes and should not be regarded as a substitute for formal mathematical analysis or experimental validation.
