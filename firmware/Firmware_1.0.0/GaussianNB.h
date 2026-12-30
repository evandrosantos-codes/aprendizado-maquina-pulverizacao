
namespace ProjetoUTFPR {
    namespace AM {
        namespace Modelo {
            class GaussianNB {
                public:
                    /**
                    * Predict class for features vector
                    */
                    int predict(float *x) {
                        float votes[2] = { 0.0f };
                        float theta[4] = { 0 };
                        float sigma[4] = { 0 };
                        theta[0] = 0.0; theta[1] = 22.841675695197; theta[2] = 74.182737450343; theta[3] = 6.519913326111;
                        sigma[0] = 2.69594e-07; sigma[1] = 9.394644771137; sigma[2] = 134.141399637642; sigma[3] = 3.545440782125;
                        votes[0] = 0.494552598678 - gauss(x, theta, sigma);
                        theta[0] = 0.333003533569; theta[1] = 22.592756183746; theta[2] = 65.973498233216; theta[3] = 8.259392226148;
                        sigma[0] = 3.496656619404; sigma[1] = 31.408481365624; sigma[2] = 368.797531141492; sigma[3] = 24.17331862812;
                        votes[1] = 0.505447401322 - gauss(x, theta, sigma);
                        // return argmax of votes
                        uint8_t classIdx = 0;
                        float maxVotes = votes[0];

                        for (uint8_t i = 1; i < 2; i++) {
                            if (votes[i] > maxVotes) {
                                classIdx = i;
                                maxVotes = votes[i];
                            }
                        }

                        return classIdx;
                    }

                    /**
                    * Predict readable class name
                    */
                    const char* predictLabel(float *x) {
                        return idxToLabel(predict(x));
                    }

                    /**
                    * Convert class idx to readable name
                    */
                    const char* idxToLabel(uint8_t classIdx) {
                        switch (classIdx) {
                            case 0:
                            return "sim";
                            case 1:
                            return "nao";
                            default:
                            return "ERRO!";
                        }
                    }

                protected:
                    /**
                    * Compute gaussian value
                    */
                    float gauss(float *x, float *theta, float *sigma) {
                        float gauss = 0.0f;

                        for (uint16_t i = 0; i < 4; i++) {
                            gauss += log(sigma[i]);
                            gauss += abs(x[i] - theta[i]) / sigma[i];
                        }

                        return gauss;
                    }
                };
            }
        }
    }
