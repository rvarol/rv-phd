import numpy as np
import math
from matplotlib import pyplot as plt
from matplotlib import cm
from scipy.fftpack import dct, idct
from mpl_toolkits.mplot3d import Axes3D  # noqa: F401 unused import

class Reconstructor():
    wavelength = 5.21
    normalized_speed_of_light = 1.633

    @staticmethod
    def resolve(frames, cycle_count):
        intensity_squared = frames * frames
        M, N, I = frames.shape

        dc_squared = np.sum(intensity_squared, axis=2) / I
        dev_sub = np.repeat(dc_squared[:, :, np.newaxis], I, axis=2)
        # dev_sub = np.matlib.repmat(dc_squared, [1, 1, I]);

        deviations = (intensity_squared - dev_sub) / 2

        alpha = [(cycle_count * 2.0 * math.pi * i) / I for i in [i for i in range(I)]]

        A = np.stack((np.cos(alpha), np.sin(alpha)), axis=1)
        Aa = np.dot(np.transpose(A), A)
        Aplus = np.linalg.solve(Aa, np.transpose(A))
        Aperm = np.swapaxes(Aplus[..., np.newaxis], 1, 2)

        Aperm1_ext = Aperm[0,:,:]
        Aperm1_ext = np.expand_dims(Aperm1_ext, axis=0)
        Aperm1_ext = np.repeat(Aperm1_ext, M, axis=0)
        Aperm1_ext = np.repeat(Aperm1_ext, N, axis=1)

        Aperm2_ext = Aperm[1,:,:]
        Aperm2_ext = np.expand_dims(Aperm2_ext, axis=0)
        Aperm2_ext = np.repeat(Aperm2_ext, M, axis=0)
        Aperm2_ext = np.repeat(Aperm2_ext, N, axis=1)

        a = np.sum(deviations * Aperm1_ext, 2)
        b = np.sum(deviations * Aperm2_ext, 2)

        delta = np.power(dc_squared, 2) - 4 * (np.power(a, 2) + np.power(b, 2))

        amplitude = np.squeeze(np.sqrt((dc_squared - np.sqrt(delta)) / 2))
        phase = np.squeeze(np.arctan2(b, a))

        return phase

    @staticmethod
    def calculate_poisson(A):
        M, N = A.shape

        DX = np.diff(A,1,axis=1) #diff(A,1,2)
        DY = np.diff(A,1,axis=0) #diff(A,1,1);
        print((np.zeros([M,1]).shape))
        print(DX.shape)
        WDXD = np.vstack((np.zeros([1,N]), DY))
        WDYD = np.hstack((np.zeros([M,1]), DX))
        WDXD = (WDXD + np.pi) % (2 * np.pi) - np.pi
        WDYD = (WDYD + np.pi) % (2 * np.pi) - np.pi
        
        #WDXD = np.unwrap(np.stack((np.zeros([1,N]), DY), axis=0))
        #WDYD = np.unwrap(np.stack((np.zeros([M,1]), DX), axis=1))
        #WDXD = np.unwrap([zeros(1,size(A,2)); DY]);
        #WDYD = np.unwrap([zeros(size(A,1),1) DX]);
        
        WDX = np.vstack((DY, np.zeros([1,N])))
        WDY = np.hstack((DX, np.zeros([M,1])))
        WDX = (WDX + np.pi) % (2 * np.pi) - np.pi
        WDY = (WDY + np.pi) % (2 * np.pi) - np.pi
        
        #WDX = np.unwrap(np.stack((DY, np.zeros([1,N])), axis=0))
        #WDY = np.unwrap(np.stack((DX, np.zeros([M,1])), axis=1))
        #WDY = np.unwrap(([DX zeros(size(A,1),1)]);
        P = (WDX - WDXD) + (WDY - WDYD)

        return P

    @staticmethod
    def unwrap_phase(wrapped_phase):
        M, N = wrapped_phase.shape

        poisson_val = Reconstructor.calculate_poisson(wrapped_phase)

        poisson_val_dct = dct(dct(poisson_val.T).T)
        phase_dct = np.zeros([M, N])

        for i in range(M): # = 1:M
            for j in range(N): # = 1:N
                if (i != 1) or (j != 1):
                    phase_dct[i,j] = poisson_val_dct[i,j] / (2 * (math.cos(math.pi * (i - 1) / M) + math.cos(math.pi * (j - 1) / N) - 2));
                else:
                    phase_dct[i,j] = poisson_val_dct[i,j];

        #Reconstructor.plot3d(phase_dct)


        unwrapped_phase = idct(idct(phase_dct.T).T) #idct2(phase_dct);
        #unwrapped_phase = dct(poisson_val.T, type=3)

        return unwrapped_phase

    @staticmethod
    def phase2depth_transmittance(phase, wavelength, normalized_speed_of_light):
        k_free = 2 * np.pi / wavelength;
        k_medium = normalized_speed_of_light * k_free;

        depth  = phase * (k_free * k_medium / (k_free - k_medium));

        return depth

    @staticmethod
    def reconstruct(frames, cycles):
        M, N, K = frames.shape

        # Resolve raw phase
        #amplitude = Reconstructor.resolve(frames, 1)

        raw_phase = Reconstructor.resolve(frames, 1)

        #unwrapped_phase = np.unwrap(raw_phase)

        # Unwrap phase
        unwrapped_phase = Reconstructor.unwrap_phase(raw_phase)


        thickness = Reconstructor.phase2depth_transmittance(unwrapped_phase, Reconstructor.wavelength, Reconstructor.normalized_speed_of_light)

        M_vector = np.asarray([i for i in range(M)])
        N_vector = np.asarray([i for i in range(N)])

        #X = np.repeat(np.transpose(M_vector), 1, N)
        M_vector = np.expand_dims(M_vector, axis=0)
        print(M_vector.shape)
        X = np.repeat(M_vector, N, axis=1)
        rX = np.reshape(np.transpose(X), M*N, order='F')
        #rY = np.repeat(np.transpose(N_vector), M, 1)
        rY = np.repeat(np.transpose(M_vector), M, axis=0)
        rZ = np.reshape(np.transpose(thickness), M*N, order='F')

        #fitZ = Reconstructor.polyfit2d(rX,rY,rZ,2,2)
        # calZ = np.matlib.feval(fitZ,[rX,rY]);
        #zz = np.transpose(np.reshape(fitZ,[N,M]))

        #thickness = thickness - zz

        print(thickness)
        
        #Reconstructor.plot3d(thickness)

        return thickness

    @staticmethod
    def plot3d(data):
        M, N = data.shape
        X, Y = np.meshgrid(range(N), range(M))

        fig = plt.figure()
        ax = fig.gca(projection='3d')

        surf = ax.plot_surface(X, Y, data, cmap=cm.coolwarm, linewidth=0, antialiased=False)
        # Add a color bar which maps values to colors.
        fig.colorbar(surf, shrink=0.5, aspect=5)

        plt.show()


    @staticmethod
    def polyfit2d(x, y, z, kx=3, ky=3, order=None):
        # grid coords
        x, y = np.meshgrid(x, y)
        # coefficient array, up to x^kx, y^ky
        coeffs = np.ones((kx+1, ky+1))

        # solve array
        a = np.zeros((coeffs.size, x.size))

        # for each coefficient produce array x^i, y^j
        for index, (j, i) in enumerate(np.ndindex(coeffs.shape)):
            # do not include powers greater than order
            if order is not None and i + j > order:
                arr = np.zeros_like(x)
            else:
                arr = coeffs[i, j] * x**i * y**j
            a[index] = arr.ravel()

        # do leastsq fitting and return leastsq result
        return np.linalg.lstsq(a.T, np.ravel(z), rcond=None)