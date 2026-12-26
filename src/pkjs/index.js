const Clay = require('pebble-clay');

const clayConfig = [
  {
    type: 'section',
    items: [
      {
        type: 'heading',
        defaultValue: 'Affichage'
      },
      {
        type: 'select',
        messageKey: 'TimeFormat12H',
        label: 'Format de l’heure',
        defaultValue: '0',
          options: [
            { label: 'Système (auto)', value: '0' },
            { label: '12 heures', value: '1' },
            { label: '24 heures', value: '2' }
          ]
      },
      {
        type: 'select',
        messageKey: 'DateFormatMDY',
        label: 'Format de la date',
        defaultValue: '0',
          options: [
            { label: 'dd/MM/yyyy', value: '0' },
            { label: 'MM/dd/yyyy', value: '1' }
          ]
      }
    ]
  },
{
  type: 'submit',
  defaultValue: 'Enregistrer'
}
];

const clay = new Clay(clayConfig);

Pebble.addEventListener('webviewclosed', function(e) {
  if (!e || !e.response) {
    return;
  }
  const dict = clay.getSettings(e.response);
  const payload = {};

  if (dict.TimeFormat12H !== undefined) {
    payload.TimeFormat12H = parseInt(dict.TimeFormat12H, 10);
  }
  if (dict.DateFormatMDY !== undefined) {
    payload.DateFormatMDY = parseInt(dict.DateFormatMDY, 10);
  }

  if (Object.keys(payload).length > 0) {
    Pebble.sendAppMessage(payload, function() {
      console.log('Clay settings sent:', JSON.stringify(payload));
    }, function(err) {
      console.log('Failed to send Clay settings:', JSON.stringify(err));
    });
  }
});
