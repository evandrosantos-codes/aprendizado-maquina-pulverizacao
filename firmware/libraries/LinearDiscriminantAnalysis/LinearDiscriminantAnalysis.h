namespace ProjetoUTFPR {
    namespace AM {
        namespace Modelo {
            class LinearDiscriminantAnalysis {
                public:
                    /**
                    * Predict class for features vector
                    */
                    float predict(float *x) {
                        if (x[3] <= 9.900000095367432) {
                            if (x[2] <= 55.5) {
                                return 1.0f;
                            }

                            else {
                                if (x[3] <= 3.0600000619888306) {
                                    return 1.0f;
                                }

                                else {
                                    if (x[0] <= 0.10000000149011612) {
                                        if (x[1] <= 15.150000095367432) {
                                            return 1.0f;
                                        }

                                        else {
                                            if (x[1] <= 29.949999809265137) {
                                                return 0.0f;
                                            }

                                            else {
                                                return 1.0f;
                                            }
                                        }
                                    }

                                    else {
                                        return 1.0f;
                                    }
                                }
                            }
                        }

                        else {
                            return 1.0f;
                        }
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
                };
            }
        }
    }