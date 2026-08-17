from flask import Flask, request, jsonify
import joblib
import pandas as pd

app = Flask(__name__)

# 1. Load model Random Forest dari Google Colab
model = joblib.load('model/rf_maintenance_model.pkl')

@app.route('/predict', methods=['POST'])
def predict():
    try:
        # 2. Menangkap data JSON yang dikirim oleh Node-RED nanti
        data = request.json
        
        # 3. Mengubah format JSON menjadi DataFrame (9 metrik)
        df = pd.DataFrame([data])
        
        # 4. Melakukan Prediksi (0 = Normal, 1 = Failure/Rusak)
        prediction = int(model.predict(df)[0])
        
        return jsonify({
            'status': 'success',
            'failure_prediction': prediction,
            'input_data': data
        })

    except Exception as e:
        return jsonify({'status': 'error', 'message': str(e)})

if __name__ == '__main__':
    # Menjalankan server di port 5000
    app.run(host='0.0.0.0', port=5000, debug=True)